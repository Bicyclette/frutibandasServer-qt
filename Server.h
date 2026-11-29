#pragma once

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QList>
#include <QJsonObject>
#include "Player.h"
#include "FrutibandasBDD.h"
#include "Game.h"

class Server : public QObject {
public:
    Server(const char * serverName, const int port);
    ~Server();
    bool isRunning() const;
    void createGame();
    int countQueueingPlayers() const;

private:
    void onNewConnection();
    void onMessageReceived(const QString & message);
    void onClientDisconnected();
    void createUser(const QJsonObject& json, QWebSocket* socket);
    void login(const QJsonObject& json, QWebSocket* socket);
    bool isLoggedIn(QWebSocket* socket) const;
    void putInQueue(QWebSocket* socket);
    void sendMessage(QWebSocket* socket, const QJsonObject & message);

private:
    QWebSocketServer m_server;
    const int m_port;
    FrutiBandasBDD m_bdd;
    QList<QWebSocket*> m_clients;
    QList<Player> m_players;
    QList<Game> m_games;
};
