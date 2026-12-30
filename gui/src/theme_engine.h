#pragma once

#include <QColor>
#include <QJsonObject>
#include <QString>

#include <memory>

class QTemporaryDir;

struct ThemeColors {
  QColor background;
  QColor surface;
  QColor sidebar;
  QColor card;
  QColor border;
  QColor accent;
  QColor accentSecondary;
  QColor text;
  QColor textMuted;
  QColor terminalBg;
  QColor terminalText;
  int radius = 12;
  QString font;
};

class ThemeEngine {
 public:
  ThemeEngine();
  ~ThemeEngine();
  QString builtInQss(const QString& preset) const;
  QString qssFromManifest(const QJsonObject& manifest,
                          bool enableWallpaper = false,
                          const QString& wallpaperPath = QString()) const;
  QString loadSkin(const QString& skinPath, bool enableWallpaper = false);
  ThemeColors colors() const { return m_lastColors; }

 private:
  std::unique_ptr<QTemporaryDir> m_skinDirectory;
  mutable ThemeColors m_lastColors;
};
