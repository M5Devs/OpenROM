#pragma once

#include <QByteArray>
#include <QList>
#include <QStringList>

struct PluginStoreEntry {
  QString id;
  QString name;
  QString version;
  QString category;
  QString description;
  QString readme;
  QString publisher;
  QString downloadUrl;
  QString sha256;
  QString icon;
  QStringList platforms;
  QStringList routes;
  int downloads = 0;
  bool publisherVerified = false;
  bool installable = false;
};

class PluginStoreCatalog {
 public:
  static bool parse(const QByteArray& json, QList<PluginStoreEntry>* entries,
                    QString* error = nullptr);
};
