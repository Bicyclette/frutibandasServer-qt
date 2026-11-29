#pragma once

#include <QByteArray>
#include <QString>
#include <sodium.h>

struct PasswordManager {
    static QString hashPassword(const QString& password) {
        QByteArray bytes = password.toUtf8();
        char hash[crypto_pwhash_STRBYTES];
        int result = crypto_pwhash_str(
            hash,
            bytes.constData(),
            static_cast<unsigned long long>(bytes.size()),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE
        );
        if (result != 0) { return {}; }
        return QString::fromLatin1(hash);
    }

    static bool verifyPassword(const QString& password, const QString& storedHash) {
        QByteArray bytes = password.toUtf8();
        QByteArray hash = storedHash.toLatin1();
        return crypto_pwhash_str_verify(hash.constData(), bytes.constData(), static_cast<unsigned long long>(bytes.size())) == 0;
    }
};
