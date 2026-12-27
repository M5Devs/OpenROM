#include "core_bridge.h"
#include "main_window.h"
#include "theme_engine.h"

#include <QApplication>
#include <QFile>
#include <QJsonDocument>
#include <QProcess>
#include <QTemporaryDir>
#include <QTabWidget>
#include <QFileInfo>
#include <QDir>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QtTest>

#include <fstream>

class OpenRomQtTests : public QObject {
  Q_OBJECT

 private slots:
  void skinManifestGeneratesQss();
  void orsSkinArchiveLoads();
  void translationsMatchArbCatalogs();
  void coreBridgeDetectsAndPlansPresets();
  void phaseTwoPagesExposeToolsSyncAndPatcherTabs();
  void syncBridgeReturnsStorageEstimate();
  void phaseTwoCoreToolsAndPatcherBridge();
  void arabicLocaleUsesRightToLeftLayout();
};

void OpenRomQtTests::skinManifestGeneratesQss() {
  ThemeEngine theme;
  const QJsonObject manifest{
      {"specVersion", 2},
      {"colors", QJsonObject{{"background", "#101020"}, {"accent", "#ff00aa"},
                              {"text", "#ffffff"}}},
      {"ui", QJsonObject{{"borderRadius", 18}}},
      {"openrom", QJsonObject{{"fontFamily", "Consolas"}}}};
  const QString qss = theme.qssFromManifest(manifest);
  QVERIFY(qss.contains(QStringLiteral("#101020")));
  QVERIFY(qss.contains(QStringLiteral("#ff00aa")));
  QVERIFY(qss.contains(QStringLiteral("18px")));
  QVERIFY(qss.contains(QStringLiteral("Consolas")));
  QVERIFY(!qss.contains(QStringLiteral("%10")));
  QVERIFY(!qss.contains(QStringLiteral("%11")));
  QVERIFY(!qss.contains(QStringLiteral("background-image")));
  QVERIFY(theme.builtInQss(QStringLiteral("Cyberpunk"))
              .contains(QStringLiteral("#ff2ea6")));
}

void OpenRomQtTests::orsSkinArchiveLoads() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString manifestPath = directory.filePath(QStringLiteral("skin.json"));
  QFile manifest(manifestPath);
  QVERIFY(manifest.open(QIODevice::WriteOnly));
  manifest.write(R"({"specVersion":2,"colors":{"background":"#121212","accent":"#00ff88"}})");
  manifest.close();
  const QString zipPath = directory.filePath(QStringLiteral("test.zip"));
  const int result = QProcess::execute(
      QStringLiteral(OPENROM_PYTHON),
      {QStringLiteral("-c"),
       QStringLiteral("import sys,zipfile; z=zipfile.ZipFile(sys.argv[1],'w'); "
                      "z.write(sys.argv[2],'skin.json'); z.close()"),
       zipPath, manifestPath});
  QCOMPARE(result, 0);
  const QString skinPath = directory.filePath(QStringLiteral("test.orskin"));
  QVERIFY(QFile::rename(zipPath, skinPath));
  ThemeEngine theme;
  const QString qss = theme.loadSkin(skinPath);
  QVERIFY(qss.contains(QStringLiteral("#121212")));
  QVERIFY(qss.contains(QStringLiteral("#00ff88")));
}

void OpenRomQtTests::translationsMatchArbCatalogs() {
  QProcess converter;
  converter.start(QStringLiteral(OPENROM_PYTHON),
                  {QStringLiteral(OPENROM_ARB_CONVERTER), QStringLiteral("--check")});
  QVERIFY2(converter.waitForFinished(30000),
           qPrintable(converter.errorString()));
  QCOMPARE(converter.exitCode(), 0);
  QVERIFY(converter.readAllStandardOutput().contains("8 locales, 453"));
}

void OpenRomQtTests::coreBridgeDetectsAndPlansPresets() {
  CoreBridge bridge;
  const QString fixture = QStringLiteral(OPENROM_REPO_ROOT) +
                          QStringLiteral("/core/tests/fixtures/smoke.iso");
  DetectedRom detected;
  QString error;
  QVERIFY2(bridge.detect(fixture, &detected, &error), qPrintable(error));
  QCOMPARE(detected.format, QStringLiteral("ISO"));
  QVERIFY(!detected.platform.isEmpty());

  const QStringList presets = bridge.presets();
  QVERIFY(presets.contains(QStringLiteral("PCSX2 (PS2)")));
  QString target;
  QVERIFY2(bridge.presetPlan(QStringLiteral("duckstation"),
                             QStringLiteral("PlayStation"), QStringLiteral("CUE"),
                             &target, &error),
           qPrintable(error));
  QCOMPARE(target, QStringLiteral("CHD"));
}

void OpenRomQtTests::phaseTwoPagesExposeToolsSyncAndPatcherTabs() {
  MainWindow window(QStringLiteral("en"));
  auto* tools = window.findChild<QTabWidget*>(QStringLiteral("toolsTabs"));
  auto* patcher = window.findChild<QTabWidget*>(QStringLiteral("patcherTabs"));
  QVERIFY(tools);
  QVERIFY(patcher);
  QCOMPARE(tools->count(), 6);
  QCOMPARE(patcher->count(), 3);
  QVERIFY(window.findChild<QWidget*>(QStringLiteral("syncPage")));
  QVERIFY(window.findChild<QListWidget*>(QStringLiteral("patchQueue")));
  QVERIFY(window.findChild<QPlainTextEdit*>(QStringLiteral("watchLog")));
}

void OpenRomQtTests::syncBridgeReturnsStorageEstimate() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString source = directory.filePath(QStringLiteral("source"));
  const QString target = directory.filePath(QStringLiteral("target"));
  QVERIFY(QDir().mkpath(source));
  OpenRomSyncOptions options{};
  const QByteArray sourceBytes = source.toUtf8();
  const QByteArray targetBytes = target.toUtf8();
  options.source_folder = sourceBytes.constData();
  options.target_folder = targetBytes.constData();
  options.dry_run = 1;
  char* response = openrom_sync_handheld_json(&options);
  QVERIFY(response);
  const QJsonDocument document = QJsonDocument::fromJson(response);
  openrom_free_string(response);
  QVERIFY(document.isObject());
  QVERIFY(document.object().contains(QStringLiteral("estimated_bytes")));
  QVERIFY(document.object().contains(QStringLiteral("free_bytes")));
  QVERIFY(document.object().value(QStringLiteral("success")).toBool());
}

void OpenRomQtTests::phaseTwoCoreToolsAndPatcherBridge() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString originalPath = directory.filePath(QStringLiteral("original.rom"));
  const QString modifiedPath = directory.filePath(QStringLiteral("modified.rom"));
  const QString patchPath = directory.filePath(QStringLiteral("change.ips"));
  const QString outputPath = directory.filePath(QStringLiteral("patched.rom"));
  QFile original(originalPath);
  QVERIFY(original.open(QIODevice::WriteOnly));
  QCOMPARE(original.write(QByteArray::fromHex("01020304")), qint64(4));
  original.close();
  QFile modified(modifiedPath);
  QVERIFY(modified.open(QIODevice::WriteOnly));
  QCOMPARE(modified.write(QByteArray::fromHex("01090304")), qint64(4));
  modified.close();

  OpenRomHashResult hash{};
  const QByteArray originalBytes = originalPath.toUtf8();
  QVERIFY(openrom_hash_file(originalBytes.constData(), &hash));
  QVERIFY(hash.crc32[0]);
  OpenRomPatchBuildResult built{};
  const QByteArray modifiedBytes = modifiedPath.toUtf8();
  const QByteArray patchBytes = patchPath.toUtf8();
  QVERIFY2(openrom_build_patch(originalBytes.constData(), modifiedBytes.constData(),
                               patchBytes.constData(), "IPS", "test", 0,
                               &built, nullptr, nullptr),
           openrom_last_error());
  OpenRomPatchChainOptions options{};
  const char* patches[] = {patchBytes.constData()};
  OpenRomPatchChainResult applied{};
  const QByteArray outputBytes = outputPath.toUtf8();
  QVERIFY2(openrom_patch_chain(originalBytes.constData(), patches, 1,
                               outputBytes.constData(), &options, &applied),
           openrom_last_error());
  QFile result(outputPath);
  QVERIFY(result.open(QIODevice::ReadOnly));
  QCOMPARE(result.readAll(), QByteArray::fromHex("01090304"));
}

void OpenRomQtTests::arabicLocaleUsesRightToLeftLayout() {
  MainWindow window(QStringLiteral("ar"));
  QCOMPARE(window.layoutDirection(), Qt::RightToLeft);
  qApp->setLayoutDirection(Qt::LeftToRight);
}

QTEST_MAIN(OpenRomQtTests)
#include "test_qt.moc"
