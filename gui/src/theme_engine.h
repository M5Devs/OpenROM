#pragma once

#include <QJsonObject>
#include <QString>

#include <memory>

class QTemporaryDir;

class ThemeEngine {
 public:
  ThemeEngine();
  ~ThemeEngine();
  QString builtInQss(const QString& preset) const;
  QString qssFromManifest(const QJsonObject& manifest,
                          bool enableWallpaper = false,
                          const QString& wallpaperPath = QString()) const;
  QString loadSkin(const QString& skinPath, bool enableWallpaper = false);

 private:
  std::unique_ptr<QTemporaryDir> m_skinDirectory;
};
