#include "main_window.h"

#include <QApplication>
#include <QCoreApplication>
#include <QIcon>
#include <QLocale>

int main(int argc, char* argv[]) {
  QApplication application(argc, argv);
  QCoreApplication::setApplicationName(QStringLiteral("OpenROM"));
  QApplication::setApplicationDisplayName(QStringLiteral("OpenROM"));
  QCoreApplication::setOrganizationName(QStringLiteral("M5Devs"));
  QCoreApplication::setOrganizationDomain(QStringLiteral("github.com/M5Devs"));
  QCoreApplication::setApplicationVersion(QStringLiteral(OPENROM_QT_VERSION));
  QApplication::setWindowIcon(QIcon(QStringLiteral(":/openrom.png")));

  const QString locale = QLocale::system().name();
  MainWindow window(locale.startsWith(QStringLiteral("ar"))
                        ? QStringLiteral("ar")
                        : QStringLiteral("en"));
  window.show();
  return application.exec();
}
