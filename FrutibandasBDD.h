#pragma once
#include <QSqlDatabase>
#include <QString>
#include <QDir>

class FrutiBandasBDD {
    public:
        FrutiBandasBDD();
        bool open();
        void close();
        bool authenticateUser(const QString& pseudo, const QString& password);
        bool registerUser(const QString& pseudo, const QString& password);
    private:
        QString m_configPath{QDir::homePath() + "/.config/frutibandas/config.ini"};
        QSqlDatabase m_db;
};
