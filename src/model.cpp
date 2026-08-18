#include "model.h"
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>
#include <QUuid>
#include <QCoreApplication>

QString Store::root() {
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).absoluteFilePath("../QtTB");
}

QString Store::groupsDir() {
    return QDir(root()).absoluteFilePath("Groups");
}

QString Store::groupDir(const QString& i) {
    return QDir(groupsDir()).absoluteFilePath(clean(i));
}

QString Store::appsDir(const QString& g) {
    return QDir(groupDir(g)).absoluteFilePath("應用");
}

QString Store::appDir(const QString& g, const QString& a) {
    return QDir(appsDir(g)).absoluteFilePath(clean(a));
}

QString Store::clean(const QString& s) {
    QString x = s.trimmed();
    for (QChar c : QString("\\/:*?\"<>|"))
        x.replace(c, '_');
    return x;
}

QString Store::makeId() {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

QList<GroupEntry> Store::groups() {
    QList<GroupEntry> r;
    QDir d(groupsDir());
    if (!d.exists())
        return r;
    
    for (QString id : d.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        QSettings s(QDir(groupDir(id)).filePath("group.ini"), QSettings::IniFormat);
        GroupEntry g;
        g.id = id;
        g.name = s.value("name", id).toString();
        g.parentId = s.value("parentId").toString();
        r << g;
    }
    return r;
}

QList<AppEntry> Store::apps(const QString& gid) {
    QList<AppEntry> r;
    QDir d(appsDir(gid));
    if (!d.exists())
        return r;
    
    for (QString id : d.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        AppEntry a;
        if (loadApp(gid, id, a))
            r << a;
    }
    return r;
}

bool Store::saveGroup(const GroupEntry& g) {
    QDir d;
    if (!d.mkpath(appsDir(g.id)))
        return false;
    
    QSettings s(QDir(groupDir(g.id)).filePath("group.ini"), QSettings::IniFormat);
    s.setValue("id", g.id);
    s.setValue("name", g.name);
    s.setValue("parentId", g.parentId);
    s.sync();
    return s.status() == QSettings::NoError;
}

bool Store::saveApp(const AppEntry& a) {
    QDir d;
    if (!d.mkpath(appDir(a.groupId, a.id)))
        return false;
    
    QSettings s(QDir(appDir(a.groupId, a.id)).filePath("setting.ini"), QSettings::IniFormat);
    s.setValue("id", a.id);
    s.setValue("name", a.name);
    s.setValue("exePath", a.exePath);
    s.setValue("iconPath", a.iconPath);
    s.setValue("backgroundPath", a.backgroundPath);
    s.setValue("arguments", a.arguments);
    s.setValue("description", a.description);
    s.setValue("minMemoryMB", a.minMemoryMB);
    s.setValue("maxMemoryMB", a.maxMemoryMB);
    s.setValue("runAsAdmin", a.runAsAdmin);
    s.sync();
    return s.status() == QSettings::NoError;
}

bool Store::loadApp(const QString& g, const QString& i, AppEntry& o) {
    QString p = QDir(appDir(g, i)).filePath("setting.ini");
    if (!QFile::exists(p))
        return false;
    
    QSettings s(p, QSettings::IniFormat);
    o.id = s.value("id", i).toString();
    o.groupId = g;
    o.name = s.value("name", i).toString();
    o.exePath = s.value("exePath").toString();
    o.iconPath = s.value("iconPath").toString();
    o.backgroundPath = s.value("backgroundPath").toString();
    o.arguments = s.value("arguments").toString();
    o.description = s.value("description").toString();
    o.minMemoryMB = s.value("minMemoryMB").toInt();
    o.maxMemoryMB = s.value("maxMemoryMB").toInt();
    o.runAsAdmin = s.value("runAsAdmin").toBool();
    return true;
}

bool Store::deleteApp(const QString& g, const QString& i) {
    return QDir(appDir(g, i)).removeRecursively();
}

bool Store::deleteGroup(const QString& i) {
    return QDir(groupDir(i)).removeRecursively();
}

QString Store::revoPath() {
    QSettings s(QDir(root()).filePath("settings.ini"), QSettings::IniFormat);
    return s.value("revoPath").toString();
}

void Store::setRevoPath(const QString& p) {
    QDir().mkpath(root());
    QSettings s(QDir(root()).filePath("settings.ini"), QSettings::IniFormat);
    s.setValue("revoPath", p);
    s.sync();
}

QString Store::fontPath() {
    QSettings s(QDir(root()).filePath("settings.ini"), QSettings::IniFormat);
    return s.value("fontPath").toString();
}

void Store::setFontPath(const QString& p) {
    QDir().mkpath(root());
    QSettings s(QDir(root()).filePath("settings.ini"), QSettings::IniFormat);
    s.setValue("fontPath", p);
    s.sync();
}
