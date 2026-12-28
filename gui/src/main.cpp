#include "main_window.h"

#include <QApplication>
#include <QCoreApplication>
#include <QIcon>
#include <QLocale>
#include <QDesktopServices>
#include <QSettings>
#include <QUrl>

class OpenRomUrlHandler : public QObject {
  Q_OBJECT
 public:
  explicit OpenRomUrlHandler(MainWindow* window) : m_window(window) {}

 public slots:
  void openUrl(const QUrl& url) { m_window->handleDeepLink(url.toString()); }

 private:
  MainWindow* m_window;
};

int main(int argc, char* argv[]) {
  QApplication application(argc, argv);
  QCoreApplication::setApplicationName(QStringLiteral("OpenROM"));
  QApplication::setApplicationDisplayName(QStringLiteral("OpenROM"));
  QCoreApplication::setOrganizationName(QStringLiteral("M5Devs"));
  QCoreApplication::setOrganizationDomain(QStringLiteral("github.com/M5Devs"));
  QCoreApplication::setApplicationVersion(QStringLiteral(OPENROM_QT_VERSION));
  QApplication::setWindowIcon(QIcon(QStringLiteral(":/openrom.png")));

  const QString systemLocale = QLocale::system().name();
  const QString fallbackLocale = systemLocale.startsWith(QStringLiteral("ar"))
      ? QStringLiteral("ar") : QStringLiteral("en");
  const QString locale = QSettings().value(QStringLiteral("ui/locale"),
                                            fallbackLocale).toString();
  MainWindow window(locale);
  OpenRomUrlHandler urlHandler(&window);
  QDesktopServices::setUrlHandler(QStringLiteral("openrom"), &urlHandler,
                                  "openUrl");
  for (const QString& argument : QCoreApplication::arguments()) {
    if (argument.startsWith(QStringLiteral("openrom://"))) {
      window.handleDeepLink(argument);
      break;
    }
  }
  window.show();
  return application.exec();
}

#include "main.moc"
