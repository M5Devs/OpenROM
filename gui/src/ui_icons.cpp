#include "ui_icons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QtMath>

namespace {
constexpr qreal kDpr = 2.0;

void drawIcon(QPainter& painter, NavIcon kind, const QColor& color) {
  QPen pen(color, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
  painter.setPen(pen);
  painter.setBrush(Qt::NoBrush);

  switch (kind) {
    case NavIcon::Converter:
      painter.drawRoundedRect(QRectF(4, 6, 16, 12), 2, 2);
      painter.drawEllipse(QPointF(12, 12), 3.4, 3.4);
      painter.drawLine(QPointF(12, 3), QPointF(12, 6));
      painter.drawLine(QPointF(9, 3), QPointF(15, 3));
      break;
    case NavIcon::Tools:
      painter.drawLine(QPointF(4, 7), QPointF(20, 7));
      painter.drawLine(QPointF(4, 12), QPointF(20, 12));
      painter.drawLine(QPointF(4, 17), QPointF(20, 17));
      painter.setBrush(color);
      painter.drawEllipse(QPointF(9, 7), 1.8, 1.8);
      painter.drawEllipse(QPointF(15, 12), 1.8, 1.8);
      painter.drawEllipse(QPointF(7, 17), 1.8, 1.8);
      break;
    case NavIcon::Sync:
      painter.drawLine(QPointF(5, 8), QPointF(17, 8));
      painter.drawLine(QPointF(17, 8), QPointF(14, 5));
      painter.drawLine(QPointF(17, 8), QPointF(14, 11));
      painter.drawLine(QPointF(19, 16), QPointF(7, 16));
      painter.drawLine(QPointF(7, 16), QPointF(10, 13));
      painter.drawLine(QPointF(7, 16), QPointF(10, 19));
      break;
    case NavIcon::Patcher:
      painter.save();
      painter.translate(12, 12);
      painter.rotate(-45);
      painter.drawRoundedRect(QRectF(-9, -4, 18, 8), 3, 3);
      painter.setBrush(color);
      painter.drawEllipse(QPointF(-4, 0), 1.0, 1.0);
      painter.drawEllipse(QPointF(4, 0), 1.0, 1.0);
      painter.restore();
      break;
    case NavIcon::Plugins:
      painter.drawRoundedRect(QRectF(7, 9, 10, 9), 2, 2);
      painter.drawLine(QPointF(9.5, 9), QPointF(9.5, 5.5));
      painter.drawLine(QPointF(14.5, 9), QPointF(14.5, 5.5));
      painter.drawArc(QRectF(8, 3.2, 8, 5), 200 * 16, 140 * 16);
      break;
    case NavIcon::Settings:
      painter.drawEllipse(QPointF(12, 12), 3.4, 3.4);
      for (int i = 0; i < 8; ++i) {
        const qreal angle = i * M_PI / 4.0;
        painter.drawLine(
            QPointF(12 + qCos(angle) * 6.4, 12 + qSin(angle) * 6.4),
            QPointF(12 + qCos(angle) * 9.2, 12 + qSin(angle) * 9.2));
      }
      break;
    case NavIcon::Theme:
      painter.drawEllipse(QPointF(12, 12), 8, 8);
      painter.setBrush(color);
      painter.drawEllipse(QPointF(9, 9), 1.1, 1.1);
      painter.drawEllipse(QPointF(14.5, 9), 1.1, 1.1);
      painter.drawEllipse(QPointF(9.5, 14.5), 1.1, 1.1);
      painter.drawEllipse(QPointF(15, 14), 1.1, 1.1);
      break;
    case NavIcon::About:
      painter.drawEllipse(QPointF(12, 12), 8, 8);
      painter.drawLine(QPointF(12, 11), QPointF(12, 16.5));
      painter.setBrush(color);
      painter.drawEllipse(QPointF(12, 8), 1.1, 1.1);
      break;
  }
}

QPixmap renderIcon(NavIcon kind, const QColor& color) {
  QPixmap pixmap(static_cast<int>(24 * kDpr), static_cast<int>(24 * kDpr));
  pixmap.fill(Qt::transparent);
  pixmap.setDevicePixelRatio(kDpr);
  QPainter painter(&pixmap);
  painter.setRenderHint(QPainter::Antialiasing, true);
  drawIcon(painter, kind, color);
  return pixmap;
}
}  // namespace

QIcon makeNavIcon(NavIcon kind, const QColor& normal, const QColor& active) {
  QIcon icon;
  icon.addPixmap(renderIcon(kind, normal), QIcon::Normal, QIcon::Off);
  icon.addPixmap(renderIcon(kind, active), QIcon::Normal, QIcon::On);
  return icon;
}

QPixmap makeHexagonLogo(int size, const QColor& accent, const QColor& text) {
  QPixmap pixmap(static_cast<int>(size * kDpr), static_cast<int>(size * kDpr));
  pixmap.fill(Qt::transparent);
  pixmap.setDevicePixelRatio(kDpr);
  QPainter painter(&pixmap);
  painter.setRenderHint(QPainter::Antialiasing, true);

  const qreal w = size;
  const qreal h = size;
  QPainterPath hexagon;
  hexagon.moveTo(w * 0.25, h * 0.04);
  hexagon.lineTo(w * 0.75, h * 0.04);
  hexagon.lineTo(w * 0.98, h * 0.5);
  hexagon.lineTo(w * 0.75, h * 0.96);
  hexagon.lineTo(w * 0.25, h * 0.96);
  hexagon.lineTo(w * 0.02, h * 0.5);
  hexagon.closeSubpath();

  QColor fill = accent;
  fill.setAlpha(42);
  painter.setBrush(fill);
  painter.setPen(QPen(accent, qMax(1.4, w * 0.055), Qt::SolidLine,
                      Qt::RoundCap, Qt::RoundJoin));
  painter.drawPath(hexagon);

  painter.setBrush(Qt::NoBrush);
  painter.setPen(QPen(text, qMax(1.4, w * 0.06), Qt::SolidLine,
                      Qt::RoundCap, Qt::RoundJoin));
  painter.drawEllipse(QRectF(w * 0.34, h * 0.31, w * 0.32, h * 0.38));
  return pixmap;
}
