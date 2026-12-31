#include "main_window.h"

#include "operation_worker.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QFileInfo>
#include <QFormLayout>
#include <QFont>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QToolButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QEventLoop>
#include <QTimer>
#include <QUrlQuery>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTextEdit>
#include <QThread>
#include <QVBoxLayout>

#include <functional>
#include <stdexcept>
#include <vector>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
}

void stylePrimaryAction(QPushButton* button) {
  button->setProperty("role", QStringLiteral("primary"));
  button->setMinimumHeight(36);
  QFont font = button->font();
  font.setBold(true);
  font.setCapitalization(QFont::AllUppercase);
  button->setFont(font);
}

void styleCompactPill(QPushButton* button) {
  button->setProperty("role", QStringLiteral("pill"));
  button->setCursor(Qt::PointingHandCursor);
  button->setFocusPolicy(Qt::NoFocus);
}

QString patchFormatLabel(const QString& path) {
  QString format = QFileInfo(path).suffix().toUpper();
  if (format == QStringLiteral("XDELTA") || format == QStringLiteral("XDELTA3") ||
      format == QStringLiteral("VCDIFF"))
    return QStringLiteral("XDELTA");
  return format.isEmpty() ? QStringLiteral("PATCH") : format;
}

QWidget* createPatchQueueCard(const QString& path, QWidget* parent,
                              std::function<void()> remove) {
  const QFileInfo file(path);
  auto* card = new QFrame(parent);
  card->setObjectName(QStringLiteral("patchQueueCard"));
  card->setToolTip(path);
  auto* layout = new QHBoxLayout(card);
  layout->setContentsMargins(12, 8, 10, 8);
  layout->setSpacing(12);

  auto* format = new QLabel(patchFormatLabel(path), card);
  format->setObjectName(QStringLiteral("formatPill"));
  format->setAlignment(Qt::AlignCenter);
  format->setMinimumWidth(58);
  layout->addWidget(format, 0, Qt::AlignVCenter);

  auto* name = new QLabel(file.fileName().isEmpty() ? path : file.fileName(), card);
  name->setObjectName(QStringLiteral("patchQueueName"));
  name->setToolTip(path);
  name->setTextInteractionFlags(Qt::TextSelectableByMouse);
  layout->addWidget(name, 1, Qt::AlignVCenter);

  auto* removeButton = new QToolButton(card);
  removeButton->setObjectName(QStringLiteral("patchQueueRemoveButton"));
  removeButton->setText(QStringLiteral("×"));
  removeButton->setToolTip(text("Remove"));
  removeButton->setCursor(Qt::PointingHandCursor);
  removeButton->setAutoRaise(true);
  QObject::connect(removeButton, &QToolButton::clicked, card, std::move(remove));
  layout->addWidget(removeButton, 0, Qt::AlignVCenter);
  return card;
}

void requireCore(int ok, const QString& fallback = QStringLiteral("Core operation failed")) {
  if (ok) return;
  char* error = openrom_last_error_copy();
  const QString message = error ? QString::fromUtf8(error) : fallback;
  openrom_free_string(error);
  throw std::runtime_error(message.toUtf8().constData());
}

QString jsonResult(char* raw) {
  if (!raw) {
    char* error = openrom_last_error_copy();
    const QString message = error ? QString::fromUtf8(error) : text("Core operation failed");
    openrom_free_string(error);
    throw std::runtime_error(message.toUtf8().constData());
  }
  const QByteArray bytes(raw);
  openrom_free_string(raw);
  const QJsonDocument document = QJsonDocument::fromJson(bytes);
  if (document.isObject() && document.object().contains(QStringLiteral("error")))
    throw std::runtime_error(document.object().value(QStringLiteral("error")).toString()
                                 .toUtf8().constData());
  return QString::fromUtf8(document.toJson(QJsonDocument::Indented));
}

void showMameAuditDetails(QWidget* parent, const QString& json) {
  const QJsonDocument document = QJsonDocument::fromJson(json.toUtf8());
  if (!document.isObject()) {
    QMessageBox::warning(parent, text("MAME / Arcade audit"),
                         text("The core returned an invalid audit report."));
    return;
  }

  const QJsonObject report = document.object();
  const QJsonArray games = report.value(QStringLiteral("games")).toArray();
  auto* dialog = new QDialog(parent);
  dialog->setObjectName(QStringLiteral("mameAuditDetailsDialog"));
  dialog->setWindowTitle(text("MAME / Arcade audit details"));
  dialog->resize(900, 520);
  auto* layout = new QVBoxLayout(dialog);
  auto* summary = new QLabel(
      text("Total: %1 | Complete: %2 | Missing sets: %3 | Incomplete sets: %4 | "
           "Missing BIOS: %5 | Missing parents: %6 | Missing CHDs: %7")
          .arg(report.value(QStringLiteral("total_games")).toInt())
          .arg(report.value(QStringLiteral("complete")).toInt())
          .arg(report.value(QStringLiteral("missing_set")).toInt())
          .arg(report.value(QStringLiteral("incomplete")).toInt())
          .arg(report.value(QStringLiteral("missing_bios")).toInt())
          .arg(report.value(QStringLiteral("missing_parent")).toInt())
          .arg(report.value(QStringLiteral("missing_chd")).toInt()),
      dialog);
  summary->setObjectName(QStringLiteral("mameAuditSummary"));
  layout->addWidget(summary);

  auto* table = new QTableWidget(dialog);
  table->setObjectName(QStringLiteral("mameAuditDetailsTable"));
  table->setColumnCount(6);
  table->setHorizontalHeaderLabels(
      {text("Game"), text("Issue"), text("Missing item"),
       text("Expected CRC32"), text("Actual CRC32"), text("Source set")});
  table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  table->horizontalHeader()->setStretchLastSection(true);
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setAlternatingRowColors(true);

  const auto addRow = [table](const QString& game, const QString& issue,
                              const QString& item, const QString& expectedCrc = QString(),
                              const QString& actualCrc = QString(),
                              const QString& sourceSet = QString()) {
    const int row = table->rowCount();
    table->insertRow(row);
    const QStringList values = {game, issue, item, expectedCrc, actualCrc, sourceSet};
    for (int column = 0; column < values.size(); ++column)
      table->setItem(row, column, new QTableWidgetItem(values.at(column)));
  };
  for (const QJsonValue& gameValue : games) {
    const QJsonObject game = gameValue.toObject();
    const QString name = game.value(QStringLiteral("name")).toString();
    const auto addSimpleEntries = [&](const QString& key, const QString& issue) {
      for (const QJsonValue& value : game.value(key).toArray()) {
        const QJsonObject entry = value.toObject();
        const QString item = entry.isEmpty()
            ? value.toString()
            : entry.value(QStringLiteral("name")).toString();
        addRow(name, issue, item,
               entry.value(QStringLiteral("expected_crc")).toString(),
               entry.value(QStringLiteral("actual_crc")).toString(),
               entry.value(QStringLiteral("from_set")).toString());
      }
    };
    addSimpleEntries(QStringLiteral("missing_roms"), text("ROM chip"));
    addSimpleEntries(QStringLiteral("missing_bios"), text("BIOS dependency"));
    addSimpleEntries(QStringLiteral("missing_parents"), text("Parent set"));
    addSimpleEntries(QStringLiteral("missing_disks"), text("CHD disk"));
    if (game.value(QStringLiteral("status")).toString() == QStringLiteral("missing") &&
        game.value(QStringLiteral("missing_roms")).toArray().isEmpty()) {
      addRow(name, text("Missing set"), QString());
    }
  }

  if (table->rowCount() == 0) {
    auto* noDetails = new QLabel(
        text("No missing chips, dependencies, or disks were reported."), dialog);
    noDetails->setObjectName(QStringLiteral("mameAuditNoDetails"));
    layout->addWidget(noDetails);
  }
  layout->addWidget(table, 1);
  auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, dialog);
  QObject::connect(buttons, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
  QObject::connect(buttons, &QDialogButtonBox::accepted, dialog, &QDialog::accept);
  layout->addWidget(buttons);
  dialog->exec();
  dialog->deleteLater();
}

QPushButton* addBrowseButton(QLineEdit* edit, QWidget* parent, bool directory,
                            const QString& title, const QString& filter = QString()) {
  auto* button = new QPushButton(text("Browse…"), parent);
  QObject::connect(button, &QPushButton::clicked, parent, [edit, parent, directory, title, filter] {
    const QString selected = directory
        ? QFileDialog::getExistingDirectory(parent, title, edit->text())
        : QFileDialog::getOpenFileName(parent, title, edit->text(), filter);
    if (!selected.isEmpty()) edit->setText(selected);
  });
  return button;
}

QWidget* pathRow(QWidget* parent, QLineEdit** editOut, bool directory,
                 const QString& title, const QString& filter = QString()) {
  auto* row = new QWidget(parent);
  auto* layout = new QHBoxLayout(row);
  layout->setContentsMargins(0, 0, 0, 0);
  auto* edit = new QLineEdit(row);
  layout->addWidget(edit, 1);
  layout->addWidget(addBrowseButton(edit, row, directory, title, filter));
  *editOut = edit;
  return row;
}

QString coreText(const char* value) {
  return QString::fromUtf8(value ? value : "");
}

QByteArray fetchJson(const QNetworkRequest& request, const QByteArray* body,
                     QString* error) {
  QNetworkAccessManager manager;
  QEventLoop loop;
  QTimer timeout;
  timeout.setSingleShot(true);
  QNetworkReply* reply = body ? manager.post(request, *body) : manager.get(request);
  QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
  QObject::connect(&timeout, &QTimer::timeout, &loop, &QEventLoop::quit);
  timeout.start(10000);
  loop.exec();
  if (reply->isRunning()) reply->abort();
  const bool ok = reply->error() == QNetworkReply::NoError;
  const QByteArray bytes = reply->readAll();
  const QString replyError = reply->errorString();
  reply->deleteLater();
  if (!ok) {
    if (error) *error = replyError;
    return {};
  }
  if (error) error->clear();
  return bytes;
}

QString lookupOnlineDatabases(const OpenRomHashResult& hash, bool hasheousEnabled,
                              bool retroAchievementsEnabled,
                              const QString& username, const QString& apiKey) {
  QStringList details;
  if (hasheousEnabled) {
    QUrl url(QStringLiteral("https://hasheous.org/api/v1/Lookup/ByHash"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("returnAllSources"), QStringLiteral("true"));
    query.addQueryItem(QStringLiteral("returnFields"), QStringLiteral("All"));
    url.setQuery(query);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      QStringLiteral("application/json"));
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::SameOriginRedirectPolicy);
    const QJsonObject body{{QStringLiteral("shA1"), coreText(hash.sha1)},
                           {QStringLiteral("mD5"), coreText(hash.md5)},
                           {QStringLiteral("crc"), coreText(hash.crc32)}};
    const QByteArray bodyBytes =
        QJsonDocument(body).toJson(QJsonDocument::Compact);
    QString error;
    const QByteArray response = fetchJson(request, &bodyBytes, &error);
    if (!error.isEmpty()) {
      details.append(QStringLiteral("Hasheous lookup failed: %1").arg(error));
    } else {
      QJsonParseError parseError{};
      const QJsonDocument document = QJsonDocument::fromJson(response, &parseError);
      QJsonObject object;
      if (document.isObject()) object = document.object();
      else if (document.isArray() && !document.array().isEmpty())
        object = document.array().first().toObject();
      if (parseError.error != QJsonParseError::NoError || object.isEmpty()) {
        details.append(QStringLiteral("Hasheous returned no match."));
      } else {
        const QString game = object.value(QStringLiteral("name")).toString();
        const QString platform = object.value(QStringLiteral("platform"))
                                     .toObject().value(QStringLiteral("name")).toString();
        details.append(game.isEmpty()
            ? QStringLiteral("Hasheous returned no match.")
            : QStringLiteral("Hasheous: %1 (%2)").arg(game, platform));
      }
    }
  }
  if (retroAchievementsEnabled) {
    if (username.trimmed().isEmpty() || apiKey.isEmpty()) {
      details.append(QStringLiteral(
          "RetroAchievements is enabled, but its username/API key are missing."));
    } else {
      QUrl url(QStringLiteral(
          "https://retroachievements.org/API/API_GetGameInfoByMD5.php"));
      QUrlQuery query;
      query.addQueryItem(QStringLiteral("z"), username);
      query.addQueryItem(QStringLiteral("y"), apiKey);
      query.addQueryItem(QStringLiteral("m"), coreText(hash.md5));
      url.setQuery(query);
      QNetworkRequest request(url);
      request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                           QNetworkRequest::SameOriginRedirectPolicy);
      QString error;
      const QByteArray response = fetchJson(request, nullptr, &error);
      if (!error.isEmpty()) {
        details.append(QStringLiteral("RetroAchievements lookup failed: %1").arg(error));
      } else {
        QJsonParseError parseError{};
        const QJsonDocument document = QJsonDocument::fromJson(response, &parseError);
        const QJsonObject object = document.isObject() ? document.object() : QJsonObject();
        const QString title = object.value(QStringLiteral("Title")).toString();
        details.append(parseError.error != QJsonParseError::NoError || title.isEmpty()
            ? QStringLiteral("RetroAchievements: not found.")
            : QStringLiteral("RetroAchievements: %1").arg(title));
      }
    }
  }
  return details.join(QLatin1Char('\n'));
}
}  // namespace

QWidget* MainWindow::createToolsPage() {
  auto* page = new QWidget(m_pages);
  page->setObjectName(QStringLiteral("toolsPage"));
  auto* outer = new QVBoxLayout(page);
  outer->setContentsMargins(28, 24, 28, 24);
  auto* content = new QWidget(page);
  content->setObjectName(QStringLiteral("toolsContent"));
  content->setMaximumWidth(1040);
  auto* layout = new QVBoxLayout(content);
  layout->setContentsMargins(0, 0, 0, 0);
  auto* title = new QLabel(text("Tools"), content);
  QFont titleFont = title->font();
  titleFont.setPointSize(21);
  titleFont.setBold(true);
  title->setFont(titleFont);
  layout->addWidget(title);
  auto* tabs = new QTabWidget(content);
  tabs->setObjectName(QStringLiteral("toolsTabs"));
  layout->addWidget(tabs, 1);
  outer->addWidget(content, 1, Qt::AlignHCenter);

  auto* compressor = new QWidget(tabs);
  auto* compressorForm = new QFormLayout(compressor);
  QLineEdit* archiveInput = nullptr;
  QLineEdit* archiveOutput = nullptr;
  compressorForm->addRow(text("Input file / archive"),
                         pathRow(compressor, &archiveInput, false, text("Select file"),
                                 text("ROM and archive files (*)")));
  compressorForm->addRow(text("Output folder"),
                         pathRow(compressor, &archiveOutput, true, text("Select output folder")));
  auto* archiveFormat = new QComboBox(compressor);
  archiveFormat->addItems({"ZIP", "7z"});
  auto* compressionLevel = new QComboBox(compressor);
  compressionLevel->addItems({"Fast", "Normal", "Maximum"});
  auto* archiveOptions = new QHBoxLayout;
  archiveOptions->addWidget(archiveFormat);
  archiveOptions->addWidget(compressionLevel);
  auto* archiveOptionsWidget = new QWidget(compressor);
  archiveOptionsWidget->setLayout(archiveOptions);
  compressorForm->addRow(text("Create format / level"), archiveOptionsWidget);
  auto* compressorButtons = new QHBoxLayout;
  auto* compressButton = new QPushButton(text("Create archive"), compressor);
  auto* extractButton = new QPushButton(text("Extract archive"), compressor);
  compressorButtons->addWidget(compressButton);
  compressorButtons->addWidget(extractButton);
  compressorForm->addRow(compressorButtons);
  connect(compressButton, &QPushButton::clicked, this, [this, archiveInput, archiveOutput,
                                                         archiveFormat, compressionLevel] {
    const QString input = archiveInput->text(), output = archiveOutput->text();
    const QByteArray in = input.toUtf8(), out = output.toUtf8();
    const QByteArray format = archiveFormat->currentText().toLower().toUtf8();
    const QByteArray level = compressionLevel->currentText().toLower().toUtf8();
    runOperation([in, out, format, level] {
      OpenRomCompressionResult result{};
      requireCore(openrom_compress(in.constData(), out.constData(), format.constData(),
                                   level.constData(), 0, &result, nullptr, nullptr));
      if (!result.success) throw std::runtime_error(result.error);
      return text("Archive created successfully.");
    });
  });
  connect(extractButton, &QPushButton::clicked, this, [this, archiveInput, archiveOutput] {
    const QByteArray archive = archiveInput->text().toUtf8();
    const QByteArray output = archiveOutput->text().toUtf8();
    runOperation([archive, output] {
      OpenRomCompressionResult result{};
      requireCore(openrom_extract_archive(archive.constData(), output.constData(), 0,
                                          &result, nullptr, nullptr));
      if (!result.success) throw std::runtime_error(result.error);
      return text("Archive extracted successfully.");
    });
  });
  tabs->addTab(compressor, text("Compressor"));

  auto* media = new QWidget(tabs);
  auto* mediaLayout = new QVBoxLayout(media);
  auto* mediaFiles = new QListWidget(media);
  mediaFiles->setObjectName(QStringLiteral("m3uFiles"));
  mediaLayout->addWidget(mediaFiles, 1);
  auto* mediaButtons = new QHBoxLayout;
  auto* addDiscs = new QPushButton(text("Add disc images"), media);
  auto* makeM3u = new QPushButton(text("Generate M3U"), media);
  auto* makeCue = new QPushButton(text("Generate CUE for BIN"), media);
  auto* editCue = new QPushButton(text("Edit CUE"), media);
  auto* mergeBins = new QPushButton(text("Merge CUE/BIN"), media);
  mediaButtons->addWidget(addDiscs);
  mediaButtons->addWidget(makeM3u);
  mediaButtons->addWidget(makeCue);
  mediaButtons->addWidget(editCue);
  mediaButtons->addWidget(mergeBins);
  mediaLayout->addLayout(mediaButtons);
  connect(addDiscs, &QPushButton::clicked, media, [mediaFiles, media] {
    const QStringList files = QFileDialog::getOpenFileNames(
        media, text("Select disc images"), QString(), text("Disc images (*)"));
    for (const QString& file : files)
      if (mediaFiles->findItems(file, Qt::MatchExactly).isEmpty()) mediaFiles->addItem(file);
  });
  connect(makeM3u, &QPushButton::clicked, this, [this, mediaFiles] {
    QStringList selected;
    for (int i = 0; i < mediaFiles->count(); ++i) selected.append(mediaFiles->item(i)->text());
    if (selected.isEmpty()) {
      const QStringList files = QFileDialog::getOpenFileNames(this, text("Select disc images"));
      selected = files;
    }
    if (selected.isEmpty()) return;
    std::vector<QByteArray> encoded;
    std::vector<const char*> paths;
    for (const QString& path : selected) encoded.push_back(path.toUtf8());
    for (const QByteArray& path : encoded) paths.push_back(path.constData());
    const QByteArray directory = QFileInfo(selected.front()).absolutePath().toUtf8();
    runOperation([encoded, paths, directory] {
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_generate_m3u(paths.data(), static_cast<int>(paths.size()),
                                       directory.constData(), 1, output, sizeof(output)));
      return QString::fromUtf8(output);
    });
  });
  connect(makeCue, &QPushButton::clicked, this, [this] {
    const QString bin = QFileDialog::getOpenFileName(this, text("Select BIN file"),
                                                      QString(), text("BIN files (*.bin)"));
    if (bin.isEmpty()) return;
    const QByteArray source = bin.toUtf8();
    const QByteArray directory = QFileInfo(bin).absolutePath().toUtf8();
    runOperation([source, directory] {
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_generate_cue(source.constData(), directory.constData(), output,
                                       sizeof(output)));
      return QString::fromUtf8(output);
    });
  });
  connect(mergeBins, &QPushButton::clicked, this, [this] {
    const QString cue = QFileDialog::getOpenFileName(this, text("Select CUE file"),
                                                      QString(), text("CUE files (*.cue)"));
    if (cue.isEmpty()) return;
    const QByteArray source = cue.toUtf8();
    const QByteArray directory = QFileInfo(cue).absolutePath().toUtf8();
    runOperation([source, directory] {
      OpenRomBinMergeResult result{};
      requireCore(openrom_merge_bins(source.constData(), directory.constData(), &result));
      return text("Merged files: ") + coreText(result.merged_bin_path) +
             QStringLiteral("\n") + coreText(result.merged_cue_path);
    });
  });
  connect(editCue, &QPushButton::clicked, media, [media] {
      const QString path = QFileDialog::getOpenFileName(media, text("Edit CUE"),
                                                         QString(), text("CUE files (*.cue)"));
      if (path.isEmpty()) return;
      QFile file(path);
      if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(media, text("CUE editor"), file.errorString());
        return;
      }
      QDialog dialog(media);
      dialog.setWindowTitle(text("CUE editor"));
      auto* layout = new QVBoxLayout(&dialog);
      auto* editor = new QTextEdit(&dialog);
      editor->setPlainText(QString::fromUtf8(file.readAll()));
      file.close();
      layout->addWidget(editor);
      auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save |
                                               QDialogButtonBox::Cancel,
                                           &dialog);
      layout->addWidget(buttons);
      QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
      QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
      if (dialog.exec() == QDialog::Accepted) {
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
          QMessageBox::warning(media, text("CUE editor"), file.errorString());
          return;
        }
        file.write(editor->toPlainText().toUtf8());
        file.close();
      }
  });
  tabs->addTab(media, text("M3U / CUE / BIN"));

  auto* romTools = new QWidget(tabs);
  auto* romLayout = new QVBoxLayout(romTools);
  QLineEdit* romPath = nullptr;
  romLayout->addWidget(pathRow(romTools, &romPath, false, text("Select ROM"),
                               text("ROM files (*)")));
  auto* romButtons = new QHBoxLayout;
  const QStringList labels = {text("Detect header"), text("Remove header"),
                              text("Add SMC header"), text("Fix checksum"),
                              text("SMD → MD"), text("MD → SMD"),
                              text("N64 → V64"), text("Trim NDS"), text("Untrim NDS")};
  std::vector<QPushButton*> toolButtons;
  for (const QString& label : labels) {
    auto* button = new QPushButton(label, romTools);
    button->setObjectName(QStringLiteral("romToolAction"));
    button->setMinimumWidth(90);
    romButtons->addWidget(button);
    toolButtons.push_back(button);
  }
  auto* romButtonContainer = new QWidget(romTools);
  romButtonContainer->setLayout(romButtons);
  romLayout->addWidget(romButtonContainer);
  auto* headerActions = new QHBoxLayout;
  auto* addInes = new QPushButton(text("Add iNES"), romTools);
  auto* addFds = new QPushButton(text("Add FDS"), romTools);
  auto* addLnx = new QPushButton(text("Add LNX"), romTools);
  auto* n64Order = new QComboBox(romTools);
  n64Order->addItems({"z64", "v64", "n64"});
  auto* n64Button = new QPushButton(text("Convert N64 order"), romTools);
  headerActions->addWidget(addInes);
  headerActions->addWidget(addFds);
  headerActions->addWidget(addLnx);
  headerActions->addWidget(n64Order);
  headerActions->addWidget(n64Button);
  auto* headerActionsWidget = new QWidget(romTools);
  headerActionsWidget->setLayout(headerActions);
  romLayout->addWidget(headerActionsWidget);
  romLayout->addStretch(1);
  auto runHeader = [this, romPath](const QString& action) {
    const QString input = romPath->text();
    if (input.isEmpty()) return;
    const QByteArray source = input.toUtf8();
    const QByteArray directory = QFileInfo(input).absolutePath().toUtf8();
    runOperation([source, directory, action] {
      if (action == "detect") {
        OpenRomHeaderInfo info{};
        requireCore(openrom_detect_header(source.constData(), &info));
        return text("System: ") + coreText(info.system) + QStringLiteral("\n") +
               text("Header bytes: ") + QString::number(info.header_size) +
               QStringLiteral("\n") + text("Confidence: ") + coreText(info.confidence);
      }
      if (action == "remove") {
        char output[OPENROM_PATH_MAX]{};
        requireCore(openrom_remove_header(source.constData(), directory.constData(), 0,
                                          output, sizeof(output)));
        return QString::fromUtf8(output);
      }
      if (action == "checksum") {
        OpenRomChecksumResult result{};
        requireCore(openrom_fix_checksum(source.constData(), directory.constData(), nullptr,
                                         0, &result));
        if (!result.fixed) throw std::runtime_error(result.error);
        return text("Checksum updated for ") + coreText(result.system);
      }
      if (action == "trim" || action == "untrim") {
        OpenRomNdsTrimResult result{};
        requireCore(openrom_trim_nds(source.constData(), directory.constData(),
                                     action == "untrim", &result));
        if (result.error[0]) throw std::runtime_error(result.error);
        return coreText(result.output_path);
      }
      const QByteArray operation = action.toUtf8();
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_transform_rom_file(source.constData(), directory.constData(),
                                             operation.constData(), output,
                                             sizeof(output)));
      return QString::fromUtf8(output);
    });
  };
  connect(toolButtons[0], &QPushButton::clicked, romTools, [runHeader] { runHeader("detect"); });
  connect(toolButtons[1], &QPushButton::clicked, romTools, [runHeader] { runHeader("remove"); });
  connect(toolButtons[2], &QPushButton::clicked, romTools, [this, romPath] {
    const QString path = romPath->text();
    if (path.isEmpty()) return;
    const QByteArray source = path.toUtf8();
    const QByteArray directory = QFileInfo(path).absolutePath().toUtf8();
    runOperation([source, directory] {
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_add_header(source.constData(), directory.constData(), "smc", 0,
                                     output, sizeof(output)));
      return QString::fromUtf8(output);
    });
  });
  connect(toolButtons[3], &QPushButton::clicked, romTools, [runHeader] { runHeader("checksum"); });
  connect(toolButtons[4], &QPushButton::clicked, romTools, [runHeader] { runHeader("smd-to-md"); });
  connect(toolButtons[5], &QPushButton::clicked, romTools, [runHeader] { runHeader("md-to-smd"); });
  connect(toolButtons[6], &QPushButton::clicked, romTools, [runHeader] { runHeader("n64-to-v64"); });
  connect(toolButtons[7], &QPushButton::clicked, romTools, [runHeader] { runHeader("trim"); });
  connect(toolButtons[8], &QPushButton::clicked, romTools, [runHeader] { runHeader("untrim"); });
  auto addHeader = [this, romPath](const char* type) {
    const QByteArray source = romPath->text().toUtf8();
    const QByteArray directory = QFileInfo(romPath->text()).absolutePath().toUtf8();
    const QByteArray header(type);
    if (source.isEmpty()) return;
    runOperation([source, directory, header] {
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_add_header(source.constData(), directory.constData(),
                                     header.constData(), 0, output, sizeof(output)));
      return QString::fromUtf8(output);
    });
  };
  connect(addInes, &QPushButton::clicked, romTools, [addHeader] { addHeader("ines"); });
  connect(addFds, &QPushButton::clicked, romTools, [addHeader] { addHeader("fds"); });
  connect(addLnx, &QPushButton::clicked, romTools, [addHeader] { addHeader("lnx"); });
  connect(n64Button, &QPushButton::clicked, romTools, [this, romPath, n64Order] {
    const QByteArray source = romPath->text().toUtf8();
    const QByteArray directory = QFileInfo(romPath->text()).absolutePath().toUtf8();
    const QByteArray operationBytes =
        (QStringLiteral("n64-to-") + n64Order->currentText()).toUtf8();
    if (source.isEmpty()) return;
    runOperation([source, directory, operationBytes] {
      char output[OPENROM_PATH_MAX]{};
      requireCore(openrom_transform_rom_file(source.constData(), directory.constData(),
                                             operationBytes.constData(), output,
                                             sizeof(output)));
      return QString::fromUtf8(output);
    });
  });
  tabs->addTab(romTools, text("Headers / Checksums"));

  auto* hasher = new QWidget(tabs);
  auto* hashLayout = new QFormLayout(hasher);
  QLineEdit* hashPath = nullptr;
  hashLayout->addRow(text("ROM file"), pathRow(hasher, &hashPath, false, text("Select ROM")));
  auto* hashButton = new QPushButton(text("Calculate CRC32 / MD5 / SHA-1 / SHA-256"), hasher);
  hashButton->setObjectName(QStringLiteral("hashCalculateButton"));
  auto* hashResult = new QPlainTextEdit(hasher);
  hashResult->setObjectName(QStringLiteral("romHashResult"));
  hashResult->setToolTip(text("Sends the file SHA-1 to hasheous.org. Enable in Settings → Online Features."));
  hashResult->setReadOnly(true);
  hashLayout->addRow(hashButton);
  hashLayout->addRow(hashResult);
  connect(hashButton, &QPushButton::clicked, this, [this, hashPath, hashResult] {
    const QByteArray source = hashPath->text().toUtf8();
    const bool hasheousEnabled = m_hasheousEnabled;
    const bool raEnabled = m_raEnabled;
    const QString username = m_raUsername;
    const QString apiKey = m_raApiKey;
    runOperation([source, hasheousEnabled, raEnabled, username, apiKey] {
      OpenRomHashResult result{};
      requireCore(openrom_hash_file(source.constData(), &result));
      QString output = QStringLiteral("CRC32: %1\nMD5: %2\nSHA-1: %3\nSHA-256: %4\nSize: %5")
          .arg(coreText(result.crc32), coreText(result.md5), coreText(result.sha1),
               coreText(result.sha256), coreText(result.size_human));
      if (hasheousEnabled || raEnabled) {
        const QString lookups = lookupOnlineDatabases(
            result, hasheousEnabled, raEnabled, username, apiKey);
        if (!lookups.isEmpty()) output += QStringLiteral("\n\n") + lookups;
      }
      return output;
    }, hashResult);
  });
  tabs->addTab(hasher, text("ROM Hasher"));

  auto* datTools = new QWidget(tabs);
  auto* datLayout = new QVBoxLayout(datTools);
  QLineEdit* datFolder = nullptr;
  QLineEdit* datFile = nullptr;
  datLayout->addWidget(pathRow(datTools, &datFolder, true, text("Select ROM folder")));
  datLayout->addWidget(pathRow(datTools, &datFile, false, text("Select DAT file"),
                               text("DAT files (*.dat *.xml);;All files (*)")));
  datFolder->setObjectName(QStringLiteral("datFolderPath"));
  datFile->setObjectName(QStringLiteral("datFilePath"));
  auto* datButtons = new QHBoxLayout;
  auto* scanButton = new QPushButton(text("ROM Renamer (DAT, dry run)"), datTools);
  auto* cleanButton = new QPushButton(text("1G1R Cleaner"), datTools);
  auto* auditButton = new QPushButton(text("MAME / Arcade audit"), datTools);
  auditButton->setObjectName(QStringLiteral("mameAuditButton"));
  auto* renameApply = new QCheckBox(text("Apply DAT renames"), datTools);
  auto* cleanApply = new QCheckBox(text("Apply 1G1R changes"), datTools);
  auto* moveDuplicates = new QCheckBox(text("Move duplicates"), datTools);
  datButtons->addWidget(scanButton);
  datButtons->addWidget(cleanButton);
  datButtons->addWidget(auditButton);
  datButtons->addWidget(renameApply);
  datButtons->addWidget(cleanApply);
  datButtons->addWidget(moveDuplicates);
  auto* datButtonsWidget = new QWidget(datTools);
  datButtonsWidget->setLayout(datButtons);
  datLayout->addWidget(datButtonsWidget);
  auto* datOutput = new QPlainTextEdit(datTools);
  datOutput->setObjectName(QStringLiteral("mameAuditOutput"));
  datOutput->setReadOnly(true);
  datLayout->addWidget(datOutput, 1);
  connect(scanButton, &QPushButton::clicked, this,
          [this, datFolder, datFile, datOutput, renameApply] {
    const bool apply = renameApply->isChecked();
    if (apply && QMessageBox::warning(
                     this, text("Apply DAT renames?"),
                     text("ROM filenames will be changed. Continue?"),
                     QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      return;
    const QByteArray folder = datFolder->text().toUtf8();
    const QByteArray dat = datFile->text().toUtf8();
    runOperation([folder, dat, apply] {
      const char* dats[] = {dat.constData()};
      char* scan = openrom_rom_scan_json(folder.constData(),
                                         dat.isEmpty() ? nullptr : dats,
                                         dat.isEmpty() ? 0 : 1);
      if (!scan) {
        char* error = openrom_last_error_copy();
        const QString message = error ? QString::fromUtf8(error) : text("ROM scan failed.");
        openrom_free_string(error);
        throw std::runtime_error(message.toUtf8().constData());
      }
      char* renamed = openrom_rename_roms_json(scan, apply ? 0 : 1);
      openrom_free_string(scan);
      return jsonResult(renamed);
    }, datOutput);
  });
  connect(cleanButton, &QPushButton::clicked, this, [this, datFolder, datOutput,
                                                      cleanApply, moveDuplicates] {
    const bool apply = cleanApply->isChecked();
    if (apply && QMessageBox::warning(
                     this, text("Apply 1G1R changes?"),
                     text("Duplicate files may be moved or removed. Continue?"),
                     QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      return;
    const QByteArray folder = datFolder->text().toUtf8();
    const int move = moveDuplicates->isChecked();
    runOperation([folder, apply, move] {
      return jsonResult(openrom_1g1r_json(folder.constData(), "USA,Europe,Japan",
                                          apply ? 0 : 1, move));
    }, datOutput);
  });
  connect(auditButton, &QPushButton::clicked, this,
          [this, datFolder, datFile, datOutput] {
    const QByteArray folder = datFolder->text().toUtf8();
    const QByteArray dat = datFile->text().toUtf8();
    runOperation([folder, dat] {
      return jsonResult(openrom_mame_audit_json(dat.constData(), folder.constData(),
                                                 1, 1, 0, 1));
    }, datOutput, [this](bool success, const QString& report) {
      if (success) showMameAuditDetails(this, report);
    });
  });
  tabs->addTab(datTools, text("DAT / Arcade"));

  auto* watch = new QWidget(tabs);
  auto* watchLayout = new QVBoxLayout(watch);
  QLineEdit* watchInput = nullptr;
  QLineEdit* watchOutput = nullptr;
  watchLayout->addWidget(pathRow(watch, &watchInput, true, text("Select watch folder")));
  watchLayout->addWidget(pathRow(watch, &watchOutput, true, text("Select output folder")));
  auto* watchOptions = new QHBoxLayout;
  auto* watchFormat = new QComboBox(watch);
  watchFormat->addItems({"CHD", "CSO", "ZSO", "RVZ", "ISO"});
  auto* watchVerify = new QCheckBox(text("--verify-after"), watch);
  auto* watchDelete = new QCheckBox(text("--delete-source"), watch);
  watchOptions->addWidget(watchFormat);
  watchOptions->addWidget(watchVerify);
  watchOptions->addWidget(watchDelete);
  auto* watchOptionsWidget = new QWidget(watch);
  watchOptionsWidget->setLayout(watchOptions);
  watchLayout->addWidget(watchOptionsWidget);
  auto* watchControls = new QHBoxLayout;
  auto* watchStart = new QPushButton(text("Start watch"), watch);
  auto* watchStop = new QPushButton(text("Stop watch"), watch);
  watchStop->setEnabled(false);
  watchControls->addWidget(watchStart);
  watchControls->addWidget(watchStop);
  auto* watchControlsWidget = new QWidget(watch);
  watchControlsWidget->setLayout(watchControls);
  watchLayout->addWidget(watchControlsWidget);
  auto* watchLog = new QPlainTextEdit(watch);
  watchLog->setObjectName(QStringLiteral("watchLog"));
  watchLog->setReadOnly(true);
  watchLayout->addWidget(watchLog, 1);
  connect(watchStart, &QPushButton::clicked, this,
          [this, watchInput, watchOutput, watchFormat, watchVerify, watchDelete,
           watchStart, watchStop, watchLog] {
    const QByteArray input = watchInput->text().toUtf8();
    const QByteArray output = watchOutput->text().toUtf8();
    const QByteArray format = watchFormat->currentText().toUtf8();
    const int verify = watchVerify->isChecked(), remove = watchDelete->isChecked();
    watchStart->setEnabled(false);
    runOperation([this, input, output, format, verify, remove] {
      OpenRomWatchHandle handle = 0;
      requireCore(openrom_watch_folder_start(input.constData(), output.constData(),
                                             format.constData(), "Normal", verify,
                                             remove, 3, 0, watchLogCallback, this,
                                             &handle));
      m_watchHandle.store(handle);
      return QStringLiteral("WATCH_HANDLE:%1").arg(static_cast<qulonglong>(handle));
    }, nullptr, [watchStart, watchStop](bool ok, const QString&) {
      watchStart->setEnabled(!ok);
      watchStop->setEnabled(ok);
    });
    Q_UNUSED(watchLog);
  });
  connect(watchStop, &QPushButton::clicked, this, [this, watchStart, watchStop] {
    const OpenRomWatchHandle handle = m_watchHandle.load();
    if (!handle) return;
    watchStop->setEnabled(false);
    runOperation([handle] {
      openrom_watch_folder_stop(handle);
      while (openrom_watch_folder_is_running(handle)) QThread::msleep(20);
      requireCore(openrom_watch_folder_stop(handle));
      return text("Watch folder stopped.");
    }, nullptr, [this, watchStart, watchStop](bool, const QString&) {
      m_watchHandle.store(0);
      watchStart->setEnabled(true);
      watchStop->setEnabled(false);
    });
  });
  tabs->addTab(watch, text("Watch Folder"));
  return page;
}

QWidget* MainWindow::createSyncPage() {
  auto* page = new QWidget(m_pages);
  page->setObjectName(QStringLiteral("syncPage"));
  auto* outer = new QVBoxLayout(page);
  outer->setContentsMargins(28, 24, 28, 24);
  auto* content = new QWidget(page);
  content->setObjectName(QStringLiteral("syncContent"));
  content->setMaximumWidth(1040);
  auto* layout = new QVBoxLayout(content);
  layout->setContentsMargins(0, 0, 0, 0);
  auto* title = new QLabel(text("Handheld Sync — Convert on Copy"), content);
  QFont titleFont = title->font();
  titleFont.setPointSize(21);
  titleFont.setBold(true);
  title->setFont(titleFont);
  layout->addWidget(title);
  auto* form = new QFormLayout;
  QLineEdit* source = nullptr;
  QLineEdit* target = nullptr;
  form->addRow(text("Source folder"), pathRow(content, &source, true, text("Select source folder")));
  form->addRow(text("Target folder"), pathRow(content, &target, true, text("Select handheld folder")));
  auto* frontend = new QComboBox(content);
  frontend->addItems({"Flat", "EmuDeck", "RetroDECK", "Batocera", "ES-DE"});
  form->addRow(text("Frontend layout"), frontend);
  auto* preferRa = new QCheckBox(text("Prefer RetroAchievements-compatible ROMs"), content);
  auto* verify = new QCheckBox(text("--verify-after"), content);
  auto* deleteSource = new QCheckBox(text("--delete-source"), content);
  auto* toggles = new QHBoxLayout;
  toggles->addWidget(preferRa);
  toggles->addWidget(verify);
  toggles->addWidget(deleteSource);
  auto* toggleWidget = new QWidget(content);
  toggleWidget->setLayout(toggles);
  form->addRow(toggleWidget);
  layout->addLayout(form);
  auto* buttons = new QHBoxLayout;
  auto* estimate = new QPushButton(text("Estimate storage"), content);
  auto* sync = new QPushButton(text("Start sync"), content);
  sync->setObjectName(QStringLiteral("startSyncButton"));
  stylePrimaryAction(sync);
  buttons->addWidget(estimate);
  buttons->addWidget(sync);
  layout->addLayout(buttons);
  auto* result = new QPlainTextEdit(content);
  result->setObjectName(QStringLiteral("syncResult"));
  result->setReadOnly(true);
  layout->addWidget(result, 1);
  outer->addWidget(content, 1, Qt::AlignHCenter);
  auto runSync = [this, source, target, frontend, preferRa, verify, deleteSource, result](bool dryRun) {
    const QByteArray in = source->text().toUtf8();
    const QByteArray out = target->text().toUtf8();
    const QByteArray layoutName = frontend->currentText() == "Flat"
        ? QByteArray() : frontend->currentText().toLower().toUtf8();
    const int ra = preferRa->isChecked(), check = verify->isChecked();
    const int remove = deleteSource->isChecked();
    runOperation([in, out, layoutName, ra, check, remove, dryRun] {
      OpenRomSyncOptions options{};
      options.source_folder = in.constData();
      options.target_folder = out.constData();
      options.frontend = layoutName.isEmpty() ? nullptr : layoutName.constData();
      options.prefer_retroachievements = ra;
      options.verify_after = check;
      options.delete_source = remove;
      options.dry_run = dryRun ? 1 : 0;
      return jsonResult(openrom_sync_handheld_json(&options));
    }, result);
  };
  connect(estimate, &QPushButton::clicked, page, [runSync] { runSync(true); });
  connect(sync, &QPushButton::clicked, page, [this, runSync, deleteSource] {
    if (deleteSource->isChecked() &&
        QMessageBox::warning(this, text("Delete source files?"),
                             text("Original files may be removed after successful sync. Continue?"),
                             QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      return;
    runSync(false);
  });
  return page;
}

void MainWindow::addPatchQueuePaths(const QStringList& paths) {
  if (!m_patchQueue) return;
  for (const QString& path : paths) {
    auto* item = new QListWidgetItem(m_patchQueue);
    item->setData(Qt::UserRole, path);
    item->setSizeHint(QSize(0, 58));
    m_patchQueue->addItem(item);
    m_patchQueue->setItemWidget(item, createPatchQueueCard(
        path, m_patchQueue, [this, path] {
          for (int i = 0; i < m_patchQueue->count(); ++i) {
            if (m_patchQueue->item(i)->data(Qt::UserRole).toString() == path) {
              delete m_patchQueue->takeItem(i);
              break;
            }
          }
        }));
  }
}

QWidget* MainWindow::createPatcherPage() {
  auto* page = new QWidget(m_pages);
  page->setObjectName(QStringLiteral("patcherPage"));
  auto* outer = new QVBoxLayout(page);
  outer->setContentsMargins(28, 24, 28, 24);
  auto* content = new QWidget(page);
  content->setObjectName(QStringLiteral("patcherContent"));
  content->setMaximumWidth(1040);
  auto* layout = new QVBoxLayout(content);
  layout->setContentsMargins(0, 0, 0, 0);
  auto* title = new QLabel(text("Patcher"), content);
  QFont titleFont = title->font();
  titleFont.setPointSize(21);
  titleFont.setBold(true);
  title->setFont(titleFont);
  layout->addWidget(title);
  auto* tabs = new QTabWidget(content);
  tabs->setObjectName(QStringLiteral("patcherTabs"));
  layout->addWidget(tabs, 1);
  outer->addWidget(content, 1, Qt::AlignHCenter);

  auto* apply = new QWidget(tabs);
  auto* applyForm = new QFormLayout(apply);
  QLineEdit *applyRom = nullptr, *applyPatch = nullptr;
  applyForm->addRow(text("ROM"), pathRow(apply, &applyRom, false, text("Select ROM")));
  applyForm->addRow(text("Patch or archive"),
                    pathRow(apply, &applyPatch, false, text("Select patch"),
                            text("Patch/archive files (*)")));
  auto* outputEdit = new QLineEdit(apply);
  auto* outputBrowse = new QPushButton(text("Choose output…"), apply);
  auto* outputRow = new QHBoxLayout;
  outputRow->addWidget(outputEdit, 1);
  outputRow->addWidget(outputBrowse);
  auto* outputRowWidget = new QWidget(apply);
  outputRowWidget->setLayout(outputRow);
  applyForm->addRow(text("Output path"), outputRowWidget);
  connect(outputBrowse, &QPushButton::clicked, apply, [outputEdit, apply] {
    const QString path = QFileDialog::getSaveFileName(apply, text("Patch output"),
                                                       outputEdit->text());
    if (!path.isEmpty()) outputEdit->setText(path);
  });
  auto* autoHeader = new QCheckBox(text("Auto strip and reinsert copier header"), apply);
  auto* fixChecksum = new QCheckBox(text("Fix checksum after patch"), apply);
  auto* overwrite = new QCheckBox(text("Overwrite output"), apply);
  auto* outputMode = new QComboBox(apply);
  outputMode->addItems({text("Use explicit path"), text("ROM name + _patched")});
  auto* applyOptions = new QHBoxLayout;
  applyOptions->addWidget(autoHeader);
  applyOptions->addWidget(fixChecksum);
  applyOptions->addWidget(overwrite);
  applyOptions->addWidget(outputMode);
  auto* applyOptionsWidget = new QWidget(apply);
  applyOptionsWidget->setLayout(applyOptions);
  applyForm->addRow(applyOptionsWidget);
  auto* applyButton = new QPushButton(text("Apply patch"), apply);
  applyButton->setObjectName(QStringLiteral("applyPatchButton"));
  stylePrimaryAction(applyButton);
  auto* applyActions = new QHBoxLayout;
  applyActions->addWidget(applyButton);
  applyActions->addStretch(1);
  auto* applyActionsWidget = new QWidget(apply);
  applyActionsWidget->setLayout(applyActions);
  applyForm->addRow(applyActionsWidget);
  connect(applyButton, &QPushButton::clicked, this,
          [this, applyRom, applyPatch, outputEdit, autoHeader, fixChecksum, overwrite,
           outputMode] {
    const QByteArray rom = applyRom->text().toUtf8();
    const QByteArray patch = applyPatch->text().toUtf8();
    QString outputPath = outputEdit->text();
    if (outputMode->currentIndex() == 1 && !applyRom->text().isEmpty()) {
      const QFileInfo romInfo(applyRom->text());
      outputPath = romInfo.absolutePath() + QLatin1Char('/') +
                   romInfo.completeBaseName() + QStringLiteral("_patched.") +
                   romInfo.suffix();
    }
    const QByteArray output = outputPath.toUtf8();
    const int header = autoHeader->isChecked(), checksum = fixChecksum->isChecked();
    const int replace = overwrite->isChecked();
    runOperation([rom, patch, output, header, checksum, replace] {
      QString patchPath = QString::fromUtf8(patch);
      QTemporaryDir extracted;
      if (patchPath.endsWith(".zip", Qt::CaseInsensitive) ||
          patchPath.endsWith(".7z", Qt::CaseInsensitive)) {
        const QByteArray archive = patchPath.toUtf8();
        const QByteArray directory = extracted.path().toUtf8();
        OpenRomCompressionResult result{};
        requireCore(openrom_extract_archive(archive.constData(), directory.constData(),
                                            0, &result, nullptr, nullptr));
        if (!result.success) throw std::runtime_error(result.error);
        QDirIterator iterator(extracted.path(), QDir::Files, QDirIterator::Subdirectories);
        patchPath.clear();
        while (iterator.hasNext()) {
          const QString candidate = iterator.next();
          const QByteArray native = candidate.toUtf8();
          if (openrom_is_supported_patch(native.constData())) {
            patchPath = candidate;
            break;
          }
        }
        if (patchPath.isEmpty()) throw std::runtime_error("No supported patch found in archive.");
      }
      const QByteArray nativePatch = patchPath.toUtf8();
      const char* patches[] = {nativePatch.constData()};
      OpenRomPatchChainOptions options{};
      options.overwrite = replace;
      options.fix_checksum = checksum;
      options.header_mode = header ? "auto" : nullptr;
      OpenRomPatchChainResult result{};
      requireCore(openrom_patch_chain(rom.constData(), patches, 1, output.constData(),
                                      &options, &result));
      if (!result.success) throw std::runtime_error(result.error);
      return coreText(result.output_path);
    });
  });
  tabs->addTab(apply, text("Apply Patch"));

  auto* queue = new QWidget(tabs);
  auto* queueLayout = new QVBoxLayout(queue);
  QLineEdit* queueRom = nullptr;
  QLineEdit* queueOutput = nullptr;
  queueLayout->addWidget(pathRow(queue, &queueRom, false, text("Select ROM")));
  auto* queueList = new QListWidget(queue);
  m_patchQueue = queueList;
  queueList->setObjectName(QStringLiteral("patchQueue"));
  queueList->setSelectionMode(QAbstractItemView::SingleSelection);
  queueList->setSpacing(4);
  queueList->setStyleSheet(QStringLiteral(
      "QListWidget#patchQueue { background: transparent; border: 0; }"
      "QListWidget#patchQueue::item { background: transparent; border: 0; }"
      "QListWidget#patchQueue::item:selected { background: transparent; }"));
  queueLayout->addWidget(queueList, 1);
  auto* queueControls = new QHBoxLayout;
  auto* addPatch = new QPushButton(QStringLiteral("+ ") + text("Add patches"), queue);
  auto* moveUp = new QPushButton(QStringLiteral("↑ ") + text("Move up"), queue);
  auto* moveDown = new QPushButton(QStringLiteral("↓ ") + text("Move down"), queue);
  auto* removePatch = new QPushButton(QStringLiteral("× ") + text("Remove"), queue);
  addPatch->setObjectName(QStringLiteral("addPatchesButton"));
  moveUp->setObjectName(QStringLiteral("movePatchUpButton"));
  moveDown->setObjectName(QStringLiteral("movePatchDownButton"));
  removePatch->setObjectName(QStringLiteral("removePatchButton"));
  for (QPushButton* button : {addPatch, moveUp, moveDown, removePatch})
    styleCompactPill(button);
  queueControls->addWidget(addPatch);
  queueControls->addWidget(moveUp);
  queueControls->addWidget(moveDown);
  queueControls->addWidget(removePatch);
  queueControls->addStretch(1);
  auto* queueControlWidget = new QWidget(queue);
  queueControlWidget->setLayout(queueControls);
  queueLayout->addWidget(queueControlWidget);
  auto* queueOutputRow = new QHBoxLayout;
  queueOutput = new QLineEdit(queue);
  auto* queueOutputBrowse = new QPushButton(text("Output…"), queue);
  queueOutputRow->addWidget(queueOutput, 1);
  queueOutputRow->addWidget(queueOutputBrowse);
  auto* queueOutputWidget = new QWidget(queue);
  queueOutputWidget->setLayout(queueOutputRow);
  queueLayout->addWidget(queueOutputWidget);
  auto* queueOptions = new QHBoxLayout;
  auto* queueOverwrite = new QCheckBox(text("Overwrite"), queue);
  auto* queueFix = new QCheckBox(text("Fix checksum"), queue);
  auto* queueHeader = new QCheckBox(text("Auto header handling"), queue);
  queueOptions->addWidget(queueOverwrite);
  queueOptions->addWidget(queueFix);
  queueOptions->addWidget(queueHeader);
  auto* queueOptionsWidget = new QWidget(queue);
  queueOptionsWidget->setLayout(queueOptions);
  queueLayout->addWidget(queueOptionsWidget);
  auto* runQueue = new QPushButton(text("Run patch queue"), queue);
  runQueue->setObjectName(QStringLiteral("runPatchQueueButton"));
  stylePrimaryAction(runQueue);
  auto* runQueueRow = new QHBoxLayout;
  runQueueRow->addWidget(runQueue);
  runQueueRow->addStretch(1);
  auto* runQueueWidget = new QWidget(queue);
  runQueueWidget->setLayout(runQueueRow);
  queueLayout->addWidget(runQueueWidget);
  const auto addQueueCard = [this](const QString& path) {
    addPatchQueuePaths(QStringList{path});
  };
  const auto queuePaths = [queueList] {
    QStringList paths;
    for (int i = 0; i < queueList->count(); ++i)
      paths.append(queueList->item(i)->data(Qt::UserRole).toString());
    return paths;
  };
  const auto rebuildQueue = [queueList, addQueueCard](const QStringList& paths,
                                                      int current) {
    queueList->clear();
    for (const QString& path : paths) addQueueCard(path);
    if (current >= 0 && current < queueList->count())
      queueList->setCurrentRow(current);
  };
  connect(addPatch, &QPushButton::clicked, queue, [queue, addQueueCard] {
    const QStringList files = QFileDialog::getOpenFileNames(
        queue, text("Add sequential patches"), QString(), text("Patch files (*)"));
    for (const QString& file : files) addQueueCard(file);
  });
  connect(moveUp, &QPushButton::clicked, queue,
          [queueList, queuePaths, rebuildQueue] {
    const int row = queueList->currentRow();
    if (row <= 0) return;
    QStringList paths = queuePaths();
    paths.move(row, row - 1);
    rebuildQueue(paths, row - 1);
  });
  connect(moveDown, &QPushButton::clicked, queue,
          [queueList, queuePaths, rebuildQueue] {
    const int row = queueList->currentRow();
    if (row < 0 || row + 1 >= queueList->count()) return;
    QStringList paths = queuePaths();
    paths.move(row, row + 1);
    rebuildQueue(paths, row + 1);
  });
  connect(removePatch, &QPushButton::clicked, queue,
          [queueList, queuePaths, rebuildQueue] {
    const int row = queueList->currentRow();
    if (row < 0) return;
    QStringList paths = queuePaths();
    paths.removeAt(row);
    rebuildQueue(paths, qMin(row, paths.size() - 1));
  });
  connect(queueOutputBrowse, &QPushButton::clicked, queue, [queueOutput, queue] {
    const QString selected = QFileDialog::getSaveFileName(queue, text("Patch output"),
                                                          queueOutput->text());
    if (!selected.isEmpty()) queueOutput->setText(selected);
  });
  connect(runQueue, &QPushButton::clicked, this,
          [this, queueRom, queueList, queueOutput, queueOverwrite, queueFix, queueHeader] {
    if (!queueList->count()) return;
    std::vector<QByteArray> encoded;
    std::vector<const char*> paths;
    for (int i = 0; i < queueList->count(); ++i)
      encoded.push_back(
          queueList->item(i)->data(Qt::UserRole).toString().toUtf8());
    for (const QByteArray& path : encoded) paths.push_back(path.constData());
    const QByteArray rom = queueRom->text().toUtf8();
    const QByteArray output = queueOutput->text().toUtf8();
    const int replace = queueOverwrite->isChecked(), checksum = queueFix->isChecked();
    const int header = queueHeader->isChecked();
    runOperation([encoded, paths, rom, output, replace, checksum, header] {
      OpenRomPatchChainOptions options{};
      options.overwrite = replace;
      options.fix_checksum = checksum;
      options.header_mode = header ? "auto" : nullptr;
      OpenRomPatchChainResult result{};
      requireCore(openrom_patch_chain(rom.constData(), paths.data(),
                                      static_cast<int>(paths.size()), output.constData(),
                                      &options, &result));
      if (!result.success) throw std::runtime_error(result.error);
      return coreText(result.output_path);
    });
  });
  tabs->addTab(queue, text("Patch Queue"));

  auto* build = new QWidget(tabs);
  auto* buildForm = new QFormLayout(build);
  QLineEdit *original = nullptr, *modified = nullptr, *buildOutput = nullptr;
  buildForm->addRow(text("Original ROM"), pathRow(build, &original, false, text("Select original")));
  buildForm->addRow(text("Modified ROM"), pathRow(build, &modified, false, text("Select modified")));
  buildOutput = new QLineEdit(build);
  auto* buildOutBrowse = new QPushButton(text("Choose output…"), build);
  auto* buildOutputRow = new QHBoxLayout;
  buildOutputRow->addWidget(buildOutput, 1);
  buildOutputRow->addWidget(buildOutBrowse);
  auto* buildOutputRowWidget = new QWidget(build);
  buildOutputRowWidget->setLayout(buildOutputRow);
  buildForm->addRow(text("Patch output / folder"), buildOutputRowWidget);
  auto* buildFormat = new QComboBox(build);
  buildFormat->addItems({"IPS", "IPS32", "BPS", "UPS", "PPF", "EBP",
                         "APS (GBA)", "APS (N64)", "xdelta"});
  buildForm->addRow(text("Format"), buildFormat);
  auto* buildDescription = new QLineEdit(build);
  buildForm->addRow(text("Description"), buildDescription);
  auto* batchBuild = new QCheckBox(text("Build patches for multiple modified ROMs"), build);
  buildForm->addRow(batchBuild);
  auto* buildButton = new QPushButton(text("Build patch"), build);
  buildButton->setObjectName(QStringLiteral("buildPatchButton"));
  stylePrimaryAction(buildButton);
  auto* buildActions = new QHBoxLayout;
  buildActions->addWidget(buildButton);
  buildActions->addStretch(1);
  auto* buildActionsWidget = new QWidget(build);
  buildActionsWidget->setLayout(buildActions);
  buildForm->addRow(buildActionsWidget);
  connect(buildOutBrowse, &QPushButton::clicked, build, [buildOutput, build, batchBuild] {
    const QString selected = batchBuild->isChecked()
        ? QFileDialog::getExistingDirectory(build, text("Select output folder"))
        : QFileDialog::getSaveFileName(build, text("Select patch output"));
    if (!selected.isEmpty()) buildOutput->setText(selected);
  });
  connect(buildButton, &QPushButton::clicked, this,
          [this, original, modified, buildOutput, buildFormat, buildDescription, batchBuild, build] {
    const QByteArray base = original->text().toUtf8();
    const QByteArray output = buildOutput->text().toUtf8();
    const QByteArray format = buildFormat->currentText().toUtf8();
    const QByteArray description = buildDescription->text().toUtf8();
    if (batchBuild->isChecked()) {
      const QStringList files = QFileDialog::getOpenFileNames(
          build, text("Select modified ROMs"), QString(), text("ROM files (*)"));
      if (files.isEmpty()) return;
      std::vector<QByteArray> encoded;
      std::vector<const char*> paths;
      for (const QString& path : files) encoded.push_back(path.toUtf8());
      for (const QByteArray& path : encoded) paths.push_back(path.constData());
      runOperation([base, output, format, description, encoded, paths] {
        return jsonResult(openrom_build_patch_batch(
            base.constData(), paths.data(), static_cast<int>(paths.size()),
            output.constData(), format.constData(), description.constData(), 0,
            nullptr, nullptr));
      });
    } else {
      const QByteArray target = modified->text().toUtf8();
      runOperation([base, target, output, format, description] {
        OpenRomPatchBuildResult result{};
        requireCore(openrom_build_patch(base.constData(), target.constData(),
                                        output.constData(), format.constData(),
                                        description.constData(), 0, &result, nullptr, nullptr));
        if (!result.success) throw std::runtime_error(result.error);
        return coreText(result.output_path);
      });
    }
  });
  tabs->addTab(build, text("Build Patch"));
  return page;
}
