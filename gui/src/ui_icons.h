#pragma once

#include <QColor>
#include <QIcon>
#include <QPixmap>

enum class NavIcon {
  Converter,
  Tools,
  Sync,
  Patcher,
  Plugins,
  Settings,
  Theme,
  About
};

QIcon makeNavIcon(NavIcon kind, const QColor& normal, const QColor& active);
QPixmap makeHexagonLogo(int size, const QColor& accent, const QColor& text);
