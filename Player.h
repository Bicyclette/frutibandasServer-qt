#pragma once

#include <QWebSocket>
#include <QString>

struct Player {
    Player(const QString & pseudo, QWebSocket* socket) :
        m_pseudo(pseudo),
        m_socket(socket)
    {}

    QString m_pseudo{};
    QWebSocket* m_socket{nullptr};
    bool m_inQueue{false};
    bool m_inGame{false};
};
