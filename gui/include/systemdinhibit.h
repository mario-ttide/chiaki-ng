#pragma once

#include <QObject>

#include <optional>

class SystemdInhibit : public QObject
{
    Q_OBJECT

public:
    SystemdInhibit(const QString &who, const QString &why, const QString &what, const QString &mode, QObject *parent = nullptr);

    void inhibit();
    void simulateUserActivity();
    void inhibitScreenSaver();
    void release();

signals:
    void sleep();
    void resume();

private slots:
    void login1PrepareForSleep(bool start);

private:
    void uninhibitScreenSaver();

    QString who;
    QString why;
    QString what;
    QString mode;
    int fd = -1;
    std::optional<uint> screensaver_cookie;
    bool screensaver_wanted = false;
    bool screensaver_pending = false;
};
