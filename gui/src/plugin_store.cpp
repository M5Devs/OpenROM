#include "plugin_store.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QUrl>

bool PluginStoreCatalog::parse(const QByteArray& json,
                               QList<PluginStoreEntry>* entries,
                               QString* error) {
  if (!entries) {
    if (error) *error = QStringLiteral("Catalog output is required.");
    return false;
  }
  entries->clear();
  QJsonParseError parseError{};
  const QJsonDocument document = QJsonDocument::fromJson(json, &parseError);
  if (parseError.error != QJsonParseError::NoError) {
    if (error) *error = parseError.errorString();
    return false;
  }
  QJsonArray rows;
  if (document.isArray()) {
    rows = document.array();
  } else if (document.isObject() &&
             document.object().value(QStringLiteral("plugins")).isArray()) {
    rows = document.object().value(QStringLiteral("plugins")).toArray();
  } else {
    if (error) *error = QStringLiteral("Catalog must be an array or contain a plugins array.");
    return false;
  }

  static const QRegularExpression validId(QStringLiteral("^[a-z][a-z0-9_-]*$"));
  static const QRegularExpression validSha(QStringLiteral("^[0-9a-fA-F]{64}$"));
  for (const QJsonValue& row : rows) {
    if (!row.isObject()) continue;
    const QJsonObject object = row.toObject();
    PluginStoreEntry entry;
    entry.id = object.value(QStringLiteral("id")).toString();
    entry.name = object.value(QStringLiteral("name")).toString();
    entry.version = object.value(QStringLiteral("version")).toString();
    entry.category = object.value(QStringLiteral("category")).toString();
    entry.description = object.value(QStringLiteral("description")).toString();
    entry.readme = object.value(QStringLiteral("readme")).toString();
    entry.publisher = object.value(QStringLiteral("publisherName")).toString();
    entry.downloadUrl = object.value(QStringLiteral("downloadUrl")).toString();
    entry.sha256 = object.value(QStringLiteral("sha256")).toString();
    entry.icon = object.value(QStringLiteral("icon")).toString();
    entry.downloads = object.value(QStringLiteral("downloads")).toInt();
    entry.publisherVerified =
        object.value(QStringLiteral("publisherVerified")).toBool();
    for (const auto& key : {QStringLiteral("platforms"), QStringLiteral("routes")}) {
      const QJsonValue values = object.value(key);
      if (!values.isArray()) continue;
      for (const QJsonValue& value : values.toArray())
        if (value.isString()) {
          if (key == QStringLiteral("platforms"))
            entry.platforms.append(value.toString());
          else
            entry.routes.append(value.toString());
        }
    }

    const QUrl download(entry.downloadUrl);
    if (!validId.match(entry.id).hasMatch() || entry.name.trimmed().isEmpty() ||
        entry.version.isEmpty())
      continue;
    entry.installable = validSha.match(entry.sha256).hasMatch() &&
        download.isValid() && download.scheme() == QStringLiteral("https") &&
        !download.host().isEmpty();
    entries->append(entry);
  }
  if (error) error->clear();
  return true;
}
