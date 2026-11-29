#include "FrutibandasBDD.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QSettings>
#include <QDebug>
#include "PasswordManager.h"

FrutiBandasBDD::FrutiBandasBDD() :
    m_db(QSqlDatabase::addDatabase("QPSQL")),
    m_configPath(QDir::homePath() + "/.config/frutibandas/config.ini")
{
    QSettings config{m_configPath, QSettings::IniFormat};
    m_db.setHostName(config.value("Database/host").toString());
    m_db.setPort(config.value("Database/port").toInt());
    m_db.setDatabaseName(config.value("Database/name").toString());
    m_db.setUserName(config.value("Database/user").toString());
}

bool FrutiBandasBDD::open() {
    if(!m_db.open()) {
        qDebug() << "BDD: " << m_db.lastError().text() << '\n';
        return false;
    }
    return true;
}

void FrutiBandasBDD::close() {
    if(m_db.isOpen()) {
        m_db.close();
    }
}

bool FrutiBandasBDD::authenticateUser(const QString& pseudo, const QString& password) {
    if (pseudo.isEmpty() || pseudo.size() > 32 || password.isEmpty() || password.size() > 32) {
        return false;
    }
    QSqlQuery query(m_db);
    query.prepare("SELECT password_hash FROM users WHERE pseudo = :pseudo");
    query.bindValue(":pseudo", pseudo);
    if(!query.exec()) {
        qWarning() << "BDD: " << query.lastError().text();
        return false;
    }
    if(!query.next()) {
        return false;
    }
    const QString password_hash = query.value("password_hash").toString();
    if(!PasswordManager::verifyPassword(password, password_hash)) {
        return false;
    }
    return true;
}

bool FrutiBandasBDD::registerUser(const QString& pseudo, const QString& password) {
    if (pseudo.isEmpty() || pseudo.size() > 32 || password.isEmpty() || password.size() > 32) {
        return false;
    }
    QString hash = PasswordManager::hashPassword(password);
    if (hash.isEmpty()) {
        qWarning() << "BDD: le hash est vide.";
        return false;
    }
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO users (pseudo, password_hash) VALUES (:pseudo, :hash)");
    query.bindValue(":pseudo", pseudo);
    query.bindValue(":hash", hash);
    if (!query.exec()) {
        qWarning() << "BDD: " << query.lastError().text();
        return false;
    }
    return true;
}
