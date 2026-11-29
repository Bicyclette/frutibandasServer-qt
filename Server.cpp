#include "Server.h"
#include <QDir>
#include <QSettings>
#include <QJsonDocument>
#include <QDebug>
#include <iostream>

Server::Server(const char * serverName, const int port) :
    m_server(serverName, QWebSocketServer::NonSecureMode),
    m_port(port) {
        if(!m_server.listen(QHostAddress::Any, m_port)) {
            qDebug() << m_server.errorString() << '\n';
        } else {
            // connect to database
            if(m_bdd.open()) {
                std::cout << "SERVER: connected to BDD." << '\n';

                // register callbacks for message processing
                connect(&m_server, &QWebSocketServer::newConnection, this, &Server::onNewConnection);
            } else {
                std::cerr << "SERVER: failed connection to BDD." << '\n';
                m_server.close();
            }
        }
    }

Server::~Server() {
    m_bdd.close();
    m_server.close();
}

bool Server::isRunning() const {
    return m_server.isListening();
}

void Server::createGame() {
    Player* p1 = nullptr;
    Player* p2 = nullptr;
    for(Player& p : m_players) {
        if(p.m_inQueue) {
            if(p1 == nullptr) { p1 = &p; }
            else if(p2 == nullptr) {
                p2 = &p;
                // we got two players, hence a game can be created
                Game game;
                game.m_p1 = p1;
                game.m_p2 = p2;
                m_games.emplace_back(game);
                p1->m_inGame = true;
                p2->m_inGame = true;
                p1->m_inQueue = false;
                p2->m_inQueue = false;
                // notify both clients
                QJsonObject response;
                response["action"] = "gameStart";
                response["board"] = m_games.back().m_board.toJson();

                sendMessage(p1->m_socket, response);
                sendMessage(p2->m_socket, response);
                break;
            }
        }
    }
}

int Server::countQueueingPlayers() const {
    int res{0};
    for(const Player & player : m_players) {
        if(player.m_inQueue) {
            res++;
        }
    }
    return res;
}

void Server::onNewConnection() {
    std::cout << "SERVER: new connection." << '\n';
    QWebSocket* client = m_server.nextPendingConnection();
    if(client == nullptr) { return; }
    m_clients.append(client);
    client->setParent(this);
    connect(client, &QWebSocket::textMessageReceived, this, &Server::onMessageReceived);
    connect(client, &QWebSocket::disconnected, this, [this, client](){
            m_clients.removeAll(client);
            m_players.removeIf([client](const Player & player){return player.m_socket == client;});
            client->deleteLater();
            });
}

void Server::onClientDisconnected() {
    disconnect();
}

void Server::onMessageReceived(const QString & message) {
    QWebSocket* socket = qobject_cast<QWebSocket*>(sender());
    if(socket == nullptr) { return; }
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if(!doc.isObject()) { return; }
    QJsonObject json = doc.object();
    const QString action = json.value("action").toString();
    // filter actions
    if(action == "createUser") {
        createUser(json, socket);
    } else if(action == "login") {
        login(json, socket);
    } else if(action == "queueing") {
        putInQueue(socket);
    }
}

void Server::createUser(const QJsonObject& json, QWebSocket* socket) {
    const QString pseudo = json.value("username").toString();
    const QString password = json.value("password").toString();

    const bool success = m_bdd.registerUser(pseudo, password);

    QJsonObject response;
    response["action"] = "createUserResponse";
    response["success"] = success;
    response["message"] = success ? "Compte survitaminé créé !!!" : "Ça manque de soleil par içi...";

    sendMessage(socket, response);
}

void Server::login(const QJsonObject& json, QWebSocket* socket) {
    const QString pseudo = json.value("username").toString();
    const QString password = json.value("password").toString();

    const bool success = m_bdd.authenticateUser(pseudo, password);

    if(success) {
        for(QWebSocket* s : m_clients) {
            if(s == socket && !isLoggedIn(socket)) {
                Player p(pseudo, socket);
                m_players.append(p);
                break;
            }
        }
    }

    QJsonObject response;
    response["action"] = "loginResponse";
    response["success"] = success;
    response["message"] = success ? "Connexion réussie" : "Identifiants incorrects";

    sendMessage(socket, response);
}

bool Server::isLoggedIn(QWebSocket* socket) const {
    for(const Player & player : m_players) {
        if(player.m_socket == socket) {
            return true;
        }
    }
    return false;
}

void Server::putInQueue(QWebSocket* socket) {
    QJsonObject response;
    response["action"] = "queueingResponse";
    for(Player & player : m_players) {
        if(player.m_socket == socket) {
            player.m_inQueue = true;
            response["success"] = true;
            sendMessage(socket, response);
            // check if any player is available to play against current player
            createGame();
            return;
        }
    }
    response["success"] = false;
    sendMessage(socket, response);
    // check if any player is available to play against current player
    createGame();
}

void Server::sendMessage(QWebSocket* socket, const QJsonObject & message) {
    QByteArray jsonResponse = QJsonDocument(message).toJson(QJsonDocument::Compact);
    socket->sendTextMessage(QString::fromUtf8(jsonResponse));
}
