#pragma once
#include <QString>
#include <QStringList>
#include <QList>

struct AppEntry {
    QString id, name, exePath, iconPath, backgroundPath, arguments, description, groupId;
    int minMemoryMB = 0, maxMemoryMB = 0;
    bool runAsAdmin = false;
};

struct GroupEntry {
    QString id, name, parentId;
};

class Store {
public:
    static QString root();
    static QString groupsDir();
    static QString groupDir(const QString& id);
    static QString appsDir(const QString& gid);
    static QString appDir(const QString& gid, const QString& aid);
    static QString clean(const QString&);
    static QString makeId();
    static QList<GroupEntry> groups();
    static QList<AppEntry> apps(const QString& gid);
    static bool saveGroup(const GroupEntry&);
    static bool saveApp(const AppEntry&);
    static bool loadApp(const QString&, const QString&, AppEntry&);
    static bool deleteApp(const QString&, const QString&);
    static bool deleteGroup(const QString&);
    static QString revoPath();
    static void setRevoPath(const QString&);
    static QString fontPath();
    static void setFontPath(const QString&);
};
