// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Russian (`ru`).
class AppLocalizationsRu extends AppLocalizations {
  AppLocalizationsRu([String locale = 'ru']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Универсальный набор для конвертации ROM';

  @override
  String get convertButton => 'Конвертировать';

  @override
  String convertButtonWithCount(int count) {
    return 'Конвертировать ($count файлов)';
  }

  @override
  String get dropZoneHint => 'Перетащите файлы ROM сюда';

  @override
  String get dropZoneSubHint => 'или нажмите для выбора';

  @override
  String get settingsTitle => 'Параметры конвертации';

  @override
  String get outputFormat => 'Формат вывода';

  @override
  String get compressionLevel => 'Уровень сжатия';

  @override
  String get compressionNormal => 'Обычный';

  @override
  String get compressionHigh => 'Высокий';

  @override
  String get compressionMax => 'Максимальный';

  @override
  String get postProcessing => 'Постобработка';

  @override
  String get verifyAfterConversion => 'Проверять после конвертации';

  @override
  String get outputDestination => 'Папка вывода';

  @override
  String get browse => 'Обзор';

  @override
  String get statusWaiting => 'Ожидание...';

  @override
  String get statusConverting => 'Конвертация...';

  @override
  String get statusDone => 'Готово';

  @override
  String get statusFailed => 'Ошибка';

  @override
  String get settingsScreen => 'Настройки';

  @override
  String get aboutScreen => 'О программе';

  @override
  String get themeScreen => 'Темы';

  @override
  String get errorCoreNotFound =>
      'Файл openrom-core отсутствует в папке приложения.';

  @override
  String get errorUnsupportedFormat =>
      'Этот формат нельзя конвертировать в выбранный формат вывода.';

  @override
  String get errorDiskSpace =>
      'Недостаточно свободного места для завершения конвертации.';

  @override
  String get errorToolFailed =>
      'Инструмент конвертации (chdman/maxcso) неожиданно завершился.';

  @override
  String get errorConversionFailed => 'Конвертация остановилась до завершения.';

  @override
  String get errorFileNotFound => 'Входной файл был перемещён или удалён.';

  @override
  String get errorOutputDirNotFound =>
      'Выбранная папка вывода больше не существует.';

  @override
  String get errorPermissionDenied =>
      'OpenROM не может записать в папку вывода.';

  @override
  String get errorCorruptedFile => 'Файл повреждён или имеет размер 0 байт.';

  @override
  String get errorUnknown =>
      'Что-то пошло не так. Возможно, это ошибка программы.';

  @override
  String get errorDetailsLabel => 'Подробности';

  @override
  String get errorSandboxPermissionTitle => 'Требуется разрешение Flatpak';

  @override
  String get errorSandboxPermission =>
      'OpenROM не может прочитать этот путь внутри песочницы Flatpak. Предоставьте доступ к этой папке в Flatseal и повторите попытку.';

  @override
  String get errorSandboxPermissionActionLabel => 'Открыть Flatseal';

  @override
  String get retryButton => 'Повторить';

  @override
  String get closeButton => 'Закрыть';

  @override
  String get reportBugButton => 'Сообщить об ошибке';

  @override
  String get clearQueue => 'Очистить очередь';

  @override
  String get removeFile => 'Удалить';

  @override
  String get openOutputFolder => 'Открыть папку вывода';

  @override
  String get patcherTitle => 'Патчер ROM';

  @override
  String get patcherRomFile => 'Файл ROM';

  @override
  String get patcherPatchFile => 'Файл патча';

  @override
  String get patcherOutputFile => 'Выходной файл';

  @override
  String get patcherSameFolder => 'Та же папка, что и ROM';

  @override
  String get patcherIgnoreChecksum => 'Игнорировать ошибки контрольной суммы';

  @override
  String get patcherApplyButton => 'Применить патч';

  @override
  String get patcherSuccess => 'Патч успешно применён!';

  @override
  String get patcherFormat => 'Формат';

  @override
  String get patcherChecksumPassed => 'пройдено';

  @override
  String get patcherChecksumSkipped => 'пропущено';

  @override
  String get patcherQueueTab => 'Очередь патчей';

  @override
  String get patcherQueueAddPatch => 'Добавить патч';

  @override
  String get patcherQueueEmpty =>
      'Добавьте патчи, чтобы применить их по порядку.';

  @override
  String get patcherQueueApplyButton => 'Применить очередь';

  @override
  String patcherQueueSuccess(int count) {
    return 'Применено патчей: $count';
  }

  @override
  String get patcherQueueRemove => 'Удалить';

  @override
  String get patcherQueueMoveUp => 'Вверх';

  @override
  String get patcherQueueMoveDown => 'Вниз';

  @override
  String get patcherQueueOverwrite => 'Перезаписать исходный ROM';

  @override
  String get patcherDropHint => 'Перетащите файлы ROM и патча сюда';

  @override
  String get toolsTitle => 'Инструменты';

  @override
  String get compressorTitle => 'Компрессор ROM';

  @override
  String get compressorAddFiles => 'Добавить файлы';

  @override
  String get compressorAddFolder => 'Добавить папку';

  @override
  String get compressorOutputFormat => 'Формат вывода';

  @override
  String get compressorLevel => 'Уровень сжатия';

  @override
  String get compressorLevelFast => 'Быстрый';

  @override
  String get compressorLevelNormal => 'Обычный';

  @override
  String get compressorLevelUltra => 'Ультра';

  @override
  String get compressorDeleteSource => 'Удалить исходник после завершения';

  @override
  String get compressorSameFolder => 'Та же папка, что и исходник';

  @override
  String compressorButton(int count) {
    return 'Сжать ($count файлов)';
  }

  @override
  String get compressorSkipped => 'Пропущено (уже сжато)';

  @override
  String get m3uTitle => 'Генератор M3U';

  @override
  String get m3uDropHint => 'Перетащите файлы диска сюда';

  @override
  String get m3uOutputLabel => 'Папка вывода';

  @override
  String get m3uButton => 'Создать M3U';

  @override
  String m3uSuccess(String filename) {
    return 'Создано: $filename';
  }

  @override
  String get cueGeneratorTitle => 'Генератор CUE';

  @override
  String get cueGeneratorBinFile => 'Файл BIN';

  @override
  String get cueGeneratorDetectedMode => 'Обнаруженный режим';

  @override
  String get cueGeneratorButton => 'Создать CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Создано: $filename';
  }

  @override
  String get binMergerTitle => 'Объединение BIN';

  @override
  String get binMergerCueFile => 'Файл CUE (многодорожечный)';

  @override
  String binMergerDetected(int count) {
    return 'Обнаружено: $count файлов BIN';
  }

  @override
  String get binMergerButton => 'Объединить BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'Объединено: $filename';
  }

  @override
  String get headerRemoverTitle => 'Удаление заголовка';

  @override
  String get headerRemoverSystem => 'Система';

  @override
  String get headerRemoverFound => 'Заголовок найден';

  @override
  String get headerRemoverNotFound => 'Заголовок не найден';

  @override
  String get headerRemoverConfidence => 'Уверенность';

  @override
  String get headerRemoverBackup => 'Сохранить резервную копию (.bak)';

  @override
  String get headerRemoverButton => 'Удалить заголовок';

  @override
  String headerRemoverSuccess(String filename) {
    return 'Чистый ROM: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Заголовок копировщика не обнаружен.';

  @override
  String get onlineFeaturesSection => 'Онлайн-функции';

  @override
  String get onlineFeaturesSub =>
      'Все функции необязательны. Без вашего согласия данные не собираются.';

  @override
  String get autoUpdateTitle => 'Проверять обновления автоматически';

  @override
  String get autoUpdateSub =>
      'Проверяет на GitHub при запуске наличие новой версии';

  @override
  String get autoUpdateCheckNow => 'Проверить сейчас';

  @override
  String autoUpdateUpToDate(String version) {
    return 'У вас последняя версия ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Доступно обновление: v$version';
  }

  @override
  String get autoUpdateDownload => 'Скачать';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'Включить проверку хеша RetroAchievements';

  @override
  String get raEnabledSub => 'Проверяет поддержку ROM перед загрузкой';

  @override
  String get raUsername => 'Имя пользователя';

  @override
  String get raApiKey => 'Ключ API';

  @override
  String get raApiKeyHint => 'Получите ключ на retroachievements.org/settings';

  @override
  String get raHashChecking => 'Проверка хеша...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Поддерживается — $title ($count достижений)';
  }

  @override
  String get raHashNotFound => '⚠️ Не найдено на RetroAchievements';

  @override
  String get raSaveCredentials => 'Сохранить';

  @override
  String get navPatch => 'Патч';

  @override
  String get navTools => 'Инструменты';

  @override
  String get navPlugins => 'Плагины';

  @override
  String get mediaTypeTitle => 'Неизвестный тип носителя';

  @override
  String mediaTypeBody(String file) {
    return 'Неизвестный тип носителя: это игра на CD или DVD?\n\nФайл: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Отмена';

  @override
  String get commonOk => 'ОК';

  @override
  String get commonAdd => 'Добавить';

  @override
  String get commonDone => 'Готово';

  @override
  String get commonApply => 'Применить';

  @override
  String get commonRemove => 'Удалить';

  @override
  String get commonInstall => 'Установить';

  @override
  String get pluginsTabInstalled => 'Установленные плагины 📦';

  @override
  String get pluginsTabStore => 'Магазин плагинов 🌐🛒';

  @override
  String get pluginsTabStudio => 'Создать / Студия 🛠️';

  @override
  String get pluginsDropTitle => 'Перетащите архив .orplug сюда';

  @override
  String get pluginsDropSubtitle =>
      'Устанавливайте инструменты ROM, расширения и собственные форматы';

  @override
  String get pluginsBrowse => 'Выбрать файл .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Установленные плагины ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Плагины пока не установлены';

  @override
  String get pluginsEmptyBody =>
      'Перетащите пакет .orplug выше или изучите плагины сообщества в магазине.';

  @override
  String get pluginsUninstall => 'Удалить';

  @override
  String get pluginsUninstallTitle => 'Удалить плагин';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'Вы уверены, что хотите удалить \"$name\" ($id)?';
  }

  @override
  String get pluginsInstallFailed => 'Не удалось установить';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name уже установлен';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name установлен';
  }

  @override
  String get storeTitle => 'Маркетплейс плагинов';

  @override
  String get storeRefresh => 'Обновить каталог';

  @override
  String get storeSubtitleLive =>
      'Официальные плагины и плагины сообщества прямо из магазина.';

  @override
  String get storeSubtitleCached =>
      'Показан последний кэшированный каталог. Переподключитесь для обновления.';

  @override
  String get storeBadgeLive => 'Онлайн';

  @override
  String get storeBadgeOffline => 'Не в сети';

  @override
  String get storeSearchHint => 'Поиск плагинов, издателей, маршрутов…';

  @override
  String get storeAll => 'Все';

  @override
  String get storeOfflineTitle => 'ROMéo не в сети';

  @override
  String get storeEmptyTitle => 'Плагины пока не опубликованы';

  @override
  String get storeNoMatchTitle => 'Нет плагинов, соответствующих фильтрам';

  @override
  String get storeOfflineBody =>
      'Магазин недоступен, а кэшированной копии нет. Проверьте подключение и обновите.';

  @override
  String get storeEmptyBody =>
      'Загляните позже — новые плагины появляются часто.';

  @override
  String get storeNoMatchBody => 'Попробуйте другой запрос или категорию.';

  @override
  String get storeVerifiedPublisher => 'Проверенный издатель';

  @override
  String get storeInstalled => 'Установлен';

  @override
  String storeByPublisher(String name) {
    return 'от $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'ядро ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Установить плагин по ссылке?';

  @override
  String get deepLinkBody =>
      'Ссылка openrom:// хочет установить плагин. Проверьте её перед продолжением.';

  @override
  String get deepLinkPlugin => 'Плагин';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Версия';

  @override
  String get deepLinkPublisher => 'Издатель';

  @override
  String get deepLinkCategory => 'Категория';

  @override
  String get deepLinkRequiresCore => 'Требуется ядро';

  @override
  String get deepLinkVerified =>
      'Перед установкой загрузка сверяется с опубликованным SHA-256.';

  @override
  String get deepLinkNotFoundTitle => 'Плагин не найден';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Плагин с ID \"$id\" не найден в каталоге магазина.';
  }

  @override
  String get studioTitle => 'Визуальная студия .orplug';

  @override
  String get studioIntro =>
      'Создайте новый плагин или откройте существующую папку проекта.';

  @override
  String get studioNew => 'Создать';

  @override
  String get studioOpen => 'Открыть';

  @override
  String get studioRescan => 'Пересканировать проект';

  @override
  String get studioIdentity => 'Идентификация';

  @override
  String get studioPluginId => 'ID плагина';

  @override
  String get studioDisplayName => 'Отображаемое имя';

  @override
  String get studioVersion => 'Версия (SemVer)';

  @override
  String get studioMinCore => 'Минимальная версия ядра';

  @override
  String get studioCategory => 'Категория';

  @override
  String get studioPublisher => 'Издатель';

  @override
  String get studioPublisherId => 'ID издателя';

  @override
  String get studioPublisherName => 'Имя издателя';

  @override
  String get studioVerified => 'Проверен';

  @override
  String get studioVerifiedTip =>
      'Проверенные издатели получают синюю галочку в магазине';

  @override
  String get studioDescriptionRoutes => 'Описание и маршруты';

  @override
  String get studioDescription => 'Описание';

  @override
  String get studioRouteHint => 'Добавить маршрут (например, ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Маршрутов пока нет.';

  @override
  String get studioBinaries => 'Двоичные файлы';

  @override
  String get studioBinariesHelp =>
      'Прикрепите один исполняемый файл на платформу. Хеши SHA-256 вычисляются автоматически при сохранении или сборке.';

  @override
  String get studioNotSet => 'не задано';

  @override
  String get studioReplace => 'Заменить';

  @override
  String get studioExecutionArgs => 'Аргументы запуска';

  @override
  String get studioPlaceholders =>
      'Плейсхолдеры: bin (исполняемый файл) · in (вход) · out (выход) · outdir (папка вывода) · cue (CUE-лист)';

  @override
  String get studioArgsTemplate => 'Шаблон аргументов';

  @override
  String get studioBuild => 'Собрать';

  @override
  String get studioSaveManifest => 'Сохранить манифест';

  @override
  String get studioValidate => 'Проверить';

  @override
  String get studioBuildPackage => 'Собрать .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Последняя сборка: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Копировать JSON для маркетплейса';

  @override
  String get studioMarketplaceCopied => 'JSON для маркетплейса скопирован';

  @override
  String get studioManifestValid => 'Манифест корректен';

  @override
  String get studioValidationIssues => 'Проблемы проверки';

  @override
  String get studioBuiltTitle => '.orplug собран';

  @override
  String get studioArchive => 'Архив';

  @override
  String get studioSize => 'Размер';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes байт';
  }

  @override
  String get studioMarketplaceEntry =>
      'Запись для маркетплейса (вставьте в каталог магазина):';

  @override
  String get studioCopyJson => 'Копировать JSON';

  @override
  String get studioNewProjectTitle => 'Выберите место создания плагина';

  @override
  String get studioOpenProjectTitle => 'Выберите папку проекта плагина';

  @override
  String get studioDefaultName => 'Мой инструмент';

  @override
  String get themeEditorTitle => 'Редактор тем';

  @override
  String get themeThemeName => 'Название темы';

  @override
  String get themePickWallpaper => 'Выберите обои (GIF, PNG, JPG или WebP)';

  @override
  String get themePickDropzone =>
      'Выберите иллюстрацию зоны перетаскивания (GIF или PNG)';

  @override
  String get themePickFont => 'Выберите шрифт интерфейса (TTF или OTF)';

  @override
  String get themeImportSkinBundle => 'Импортировать пакет .orskin';

  @override
  String get themeExportSkinBundle => 'Экспортировать пакет .orskin';

  @override
  String get themeImportShort => 'Импортировать .orskin';

  @override
  String get themeExportShort => 'Экспортировать .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Не удалось импортировать: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Не удалось экспортировать: $error';
  }

  @override
  String themeImported(String name) {
    return 'Тема \"$name\" импортирована';
  }

  @override
  String themeExported(String path) {
    return 'Экспортировано в $path';
  }

  @override
  String get themePickColor => 'Выбрать цвет';

  @override
  String get themeHue => 'Оттенок';

  @override
  String get themeSaturation => 'Насыщенность';

  @override
  String get themeValue => 'Яркость';

  @override
  String get themeColors => 'Цвета';

  @override
  String get themeBackground => 'Фон';

  @override
  String get themeSurface => 'Поверхность';

  @override
  String get themeAccent => 'Акцент';

  @override
  String get themeTextPrimary => 'Основной текст';

  @override
  String get themeTextSecondary => 'Вторичный текст';

  @override
  String get themeSidebarBg => 'Фон боковой панели';

  @override
  String get themeCardBg => 'Фон карточек';

  @override
  String get themeTerminalBg => 'Фон терминала';

  @override
  String get themeTerminalText => 'Текст терминала';

  @override
  String get themeGeometry => 'Геометрия темы и обои';

  @override
  String get themeCornerRadius => 'Радиус углов';

  @override
  String get themeWallpaperOpacity => 'Непрозрачность обоев';

  @override
  String get themeWallpaperBlur => 'Размытие обоев';

  @override
  String get themeChooseWallpaper => 'Выбрать обои';

  @override
  String get themeChooseDropzone => 'Выбрать зону перетаскивания';

  @override
  String get themeChooseFont => 'Выбрать шрифт';

  @override
  String get themeSidebarTabs => 'Вкладки боковой панели';

  @override
  String get themeSidebarTabsHelp =>
      'Снимите флажок с вкладки, чтобы скрыть её из боковой панели и навигации.';

  @override
  String get themeSaveTheme => 'Сохранить тему';

  @override
  String get themeLivePreview => 'Предпросмотр в реальном времени';

  @override
  String get settingsLanguage => 'Язык';

  @override
  String get settingsAudioCodec => 'Аудиокодек CD (CHD)';

  @override
  String get settingsCodecFlac => 'Без потерь (FLAC) — рекомендуется';

  @override
  String get settingsCodecVorbis => 'Максимальное сжатие (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Запускает chdman verify для новых файлов CHD';

  @override
  String get settingsSameFolder => 'Та же папка, что и исходный файл';

  @override
  String get settingsSelectDir => 'Выбрать папку...';

  @override
  String get settingsThemeSystem => 'Система';

  @override
  String get settingsThemeLight => 'Светлая';

  @override
  String get settingsThemeDark => 'Тёмная';

  @override
  String get settingsUpdateError => 'Ошибка при проверке обновлений';

  @override
  String get settingsRaSaved => 'Учётные данные RetroAchievements сохранены';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Включить поиск хеша Hasheous';

  @override
  String get settingsHasheousSub =>
      'Определяет игры, отправляя SHA-1 ROM на hasheous.org. По умолчанию выключено; отправляется только хеш файла.';

  @override
  String get batchTitle => 'Пакет завершён! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Вы сэкономили $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'игр',
      one: 'игры',
    );
    return '(сокращение на $percent) для $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'файлов',
      one: 'файл',
    );
    return 'Все $count $_temp0 успешно обработаны!';
  }

  @override
  String get batchAwesome => 'Отлично!';

  @override
  String get hasheousUnknown => 'Неизвестное название';

  @override
  String hasheousMore(int count) {
    return '+ ещё $count';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Подтверждено в $source';
  }

  @override
  String get hasheousNoMatch => 'Совпадений в базах сохранности не найдено.';

  @override
  String get toolsTabCue => 'Редактор CUE';

  @override
  String get toolsTabRenamer => 'Переименование ROM';

  @override
  String get toolsTab1g1r => 'Очистка 1G1R';

  @override
  String get toolsTabHasher => 'Инструмент хеширования ROM';

  @override
  String get toolsWatchTitle => 'Отслеживаемая папка';

  @override
  String get toolsArcadeTitle => 'Аркады / MAME';

  @override
  String get toolsHasherIntro =>
      'Вычисляет CRC32, MD5, SHA-1 и SHA-256 за один потоковый проход.';

  @override
  String get toolsHasherDrop => 'Перетащите ROM сюда или нажмите для выбора';

  @override
  String get toolsChooseFile => 'Выбрать файл';

  @override
  String get toolsComputeHashes => 'Вычислить хеши';

  @override
  String get toolsResults => 'Результаты';

  @override
  String get toolsCopyAll => 'Копировать всё';

  @override
  String get toolsFileSize => 'Размер файла';

  @override
  String get toolsIdentifying => 'Определение…';

  @override
  String get toolsIdentifyGame => 'Определить игру (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Отправляет SHA-1 файла на hasheous.org. Включите в Настройки → Онлайн-функции.';

  @override
  String get toolsWatchStopped => 'Отслеживание остановлено.';

  @override
  String get toolsWatchNeedFolders =>
      'Сначала выберите папку входа и папку вывода.';

  @override
  String get toolsChooseFolder => 'Выбрать папку…';

  @override
  String get toolsWatchIntro =>
      'Автоматически конвертирует ROM при появлении в папке.';

  @override
  String get toolsInputFolder => 'Папка входа';

  @override
  String get toolsOutputFolder => 'Папка вывода';

  @override
  String get toolsTargetFormat => 'Целевой формат';

  @override
  String get toolsDeleteSource => 'Удалить исходник после конвертации';

  @override
  String get toolsStopWatching => 'Остановить отслеживание';

  @override
  String get toolsStartWatching => 'Начать отслеживание';

  @override
  String get toolsActive => 'Активно';

  @override
  String get toolsLiveLog => 'Журнал в реальном времени';

  @override
  String get toolsNoActivity => 'Активности пока нет.';

  @override
  String themeSaved(String name) {
    return 'Тема \"$name\" сохранена!';
  }

  @override
  String get toolsClearCompleted => 'Очистить завершённые';

  @override
  String get toolsOpenCue => 'Открыть .cue';

  @override
  String get toolsSave => 'Сохранить';

  @override
  String get toolsSelectMameDat => 'Выбрать файл MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'DAT не выбран';

  @override
  String get toolsSelectArcadeRomsFolder => 'Выбрать папку ROM аркад';

  @override
  String get toolsNoFolderSelected => 'Папка не выбрана';

  @override
  String get toolsAuditArcadeCollection => 'Проверить коллекцию аркад';

  @override
  String get toolsArcadeIntro =>
      'Сверяет наборы ROM аркад с MAME XML / Logiqx DAT — проверяет CRC чипов, зависимости BIOS и родительских наборов, а также образы CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Менеджер аркад / MAME';

  @override
  String get toolsAuditingCollection => 'Проверка коллекции…';

  @override
  String toolsAuditFailed(String error) {
    return 'Проверка не удалась: $error';
  }

  @override
  String get toolsSelectFolder => 'Выбрать папку';

  @override
  String get toolsImportDat => 'Импортировать DAT';

  @override
  String get toolsRomCollectionFolder => 'Папка коллекции ROM';

  @override
  String get toolsDatLibrary => 'Библиотека DAT';

  @override
  String get toolsRomFolder => 'Папка ROM';

  @override
  String get toolsScan => 'Сканировать';

  @override
  String get toolsDryRun => 'Пробный запуск';

  @override
  String get toolsDryRunPreview => 'Пробный запуск / Предпросмотр';

  @override
  String get toolsNoDatsImported =>
      'DAT ещё не импортированы. Импортируйте файл DAT No-Intro или Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Приоритет регионов';

  @override
  String get toolsDatImported => 'DAT успешно импортирован';

  @override
  String toolsImportFailed(String error) {
    return 'Не удалось импортировать: $error';
  }

  @override
  String get toolsScanning => 'Сканирование...';

  @override
  String toolsScanFailed(String error) {
    return 'Не удалось отсканировать: $error';
  }

  @override
  String get toolsSimulating => 'Моделирование...';

  @override
  String get toolsRenaming => 'Переименование...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count файлов будет переименовано (пробный запуск)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count файлов успешно переименовано';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Не удалось переименовать: $error';
  }

  @override
  String get toolsPreviewRename => 'Предпросмотр переименования';

  @override
  String get toolsRename => 'Переименовать';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Результаты: $matched совпадений · $unmatched без совпадений';
  }

  @override
  String get toolsMissingChdDisks => 'Отсутствующие диски CHD';

  @override
  String get toolsRequiredChdImage => 'требуется образ CHD';

  @override
  String get settingsPerformance => 'Производительность';

  @override
  String get settingsSimdMode => 'Режим SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'Ускорьте создание и извлечение CHD с помощью сборки chdman с оптимизацией SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'О режиме SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'Режим SIMD использует отдельную сборку chdman-simd на x86_64. Она добавляет конвейер с тройной буферизацией, распаковывающий следующие блоки CHD во время хеширования текущего, хеширование AVX2 и SHA-NI с диспетчеризацией во время выполнения, inflate zlib-ng и настройку FLAC/LZMA. Создание и извлечение CHD обычно до ~3x быстрее, а выходной .chd остаётся побайтово идентичным. Процессоры без AVX2 или SHA-NI автоматически используют оптимизированные пути SSE2. На ARM64 или если chdman-simd не установлен, OpenROM автоматически переходит на стандартный chdman.';

  @override
  String get pluginRunAction => 'Запустить';

  @override
  String get pluginRunning => 'Выполняется...';

  @override
  String pluginRunSuccess(String name) {
    return '$name успешно завершён';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Не удалось выполнить действие плагина: $error';
  }

  @override
  String get pluginTrustVerified => 'Проверенный издатель';

  @override
  String get pluginTrustScript =>
      'Скриптовый плагин — выполняет код на этом устройстве';

  @override
  String get pluginTrustUnverified => 'Непроверенный издатель';

  @override
  String get pluginUiTitle => 'Плагин';

  @override
  String get pluginUiDescription => 'Заполните поля и выполните действие.';

  @override
  String get pluginUiSelectFile => 'Выбрать файл';

  @override
  String get pluginUiSelectFiles => 'Выбрать файлы';

  @override
  String get pluginUiSaveFile => 'Выбрать выходной файл';

  @override
  String get pluginUiSelectFolder => 'Выбрать папку';

  @override
  String get pluginUiOutputDir => 'Папка вывода';

  @override
  String get pluginUiChooseOption => 'Выберите вариант';

  @override
  String get pluginUiRequired => 'Обязательно';

  @override
  String get pluginUiRun => 'Выполнить действие';

  @override
  String get pluginUiNoUi => 'Этот плагин не предоставляет интерфейс.';

  @override
  String get pluginUiRequiredFields => 'Сначала заполните обязательные поля.';

  @override
  String get pluginUiLog => 'Вывод';

  @override
  String pluginUiExitCode(int code) {
    return 'Код выхода: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Этот плагин выполняет скрипт вне песочницы OpenROM. Запускайте только доверенные плагины.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Неподдерживаемый элемент интерфейса: $type';
  }

  @override
  String get patcherOutputNaming => 'Имя вывода';

  @override
  String get patcherNamingSuffix => 'Суффикс (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Имя файла патча';

  @override
  String get patcherArchiveRom => 'Архив — ROM патчится на месте';

  @override
  String get patcherBatchBuild => 'Пакетная сборка';

  @override
  String get patcherBatchHint =>
      'Создайте один патч для каждого изменённого ROM';

  @override
  String get patcherBatchModified => 'Изменённые ROM';

  @override
  String get patcherBatchAddFiles => 'Добавить файлы';

  @override
  String get patcherBatchEmpty => 'Изменённые ROM пока не добавлены.';

  @override
  String get patcherBatchOutputDir => 'Папка вывода';

  @override
  String get patcherBatchRun => 'Собрать патчи';

  @override
  String get patcherBatchResults => 'Результаты пакета';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Собрано: $built • Ошибок: $failed';
  }

  @override
  String get patcherAutoDetected => 'auto-detected';

  @override
  String get patcherSspWarning =>
      'SSP patches modify the BIN file directly. Make a backup copy before patching!';

  @override
  String get patcherOriginalRom => 'Original ROM (Source)';

  @override
  String get patcherModifiedRom => 'Modified ROM (Target)';

  @override
  String get patcherOutputPatchFile => 'Output Patch File';

  @override
  String get patcherCreateButton => 'Create Patch';

  @override
  String get patcherBuildTab => 'Build Patch';

  @override
  String get patcherBuildSuccess => 'Patch Created Successfully!';

  @override
  String get patcherSelectOutputFile => 'Select Output File';

  @override
  String get patcherSelectPatchOutputFile => 'Select Patch Output File';

  @override
  String get presetTitle => 'Пресет эмулятора';

  @override
  String get presetNone => 'Нет';

  @override
  String get presetNoneDesc => 'Используется формат, выбранный в настройках.';

  @override
  String get presetAuto => 'Авто (лучший для каждой консоли)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'Образы дисков PS2 -> CHD в режиме DVD. Один файл на игру, быстро просматривать в PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'Образы дисков PS1 -> CHD в режиме CD. Многодисковые игры получают плейлист M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ISO PSP -> CSO с блоками по 2048 байт для PPSSPP и PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'Образы GameCube и Wii -> RVZ (zstd:5). Меньше ISO и быстро загружается.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Лучший формат для каждой консоли, копируется в папки EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Лучший формат для каждой консоли, копируется в папки RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Лучший формат для каждой консоли, копируется в папки Batocera.';

  @override
  String get deleteSourceAfterConversion =>
      'Удалить исходник после конвертации';

  @override
  String get settingsDeleteSourceSub =>
      'Только после успешной проверки целостности.';

  @override
  String get settingsDeleteSourceWarning =>
      'Внимание: исходные файлы удаляются безвозвратно. Сохраняйте резервные копии.';

  @override
  String get syncTitle => 'Синхронизация с портативной консолью';

  @override
  String get syncIntro =>
      'Конвертируйте и копируйте только отсутствующие игры на SD-карту или портативную консоль. Существующие целевые файлы пропускаются.';

  @override
  String get syncSourceFolder => 'Исходная папка';

  @override
  String get syncTargetFolder => 'Целевая папка (SD-карта)';

  @override
  String get syncFrontend => 'Структура папок';

  @override
  String get syncPreset => 'Пресет';

  @override
  String get syncFrontendNone => 'Плоская (без папок консолей)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Предпочитать издания RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'При наличии дубликатов сохраняйте издание, которое распознаёт RA.';

  @override
  String get syncVerifyAfter => 'Проверять после конвертации';

  @override
  String get syncVerifyAfterSub =>
      'Проверяет выход CHD/nintool и данные CSO перед завершением.';

  @override
  String get syncDeleteSource => 'Удалить исходник после синхронизации';

  @override
  String get syncDeleteSourceSub =>
      'Только после успешной проверки целостности.';

  @override
  String get syncDeleteSourceWarning =>
      'Внимание: исходные файлы удаляются безвозвратно. Сохраняйте резервные копии.';

  @override
  String get syncEstimate => 'Оценить';

  @override
  String get syncStart => 'Начать синхронизацию';

  @override
  String get syncChooseFolders => 'Выберите исходную и целевую папки.';

  @override
  String get syncPlanTitle => 'План синхронизации';

  @override
  String syncPlanScanned(String count) {
    return 'Просканировано файлов: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Требуется: $required - Свободно: $free';
  }

  @override
  String get syncNotEnoughSpace =>
      'Недостаточно свободного места на целевом носителе.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Конвертировано: $converted - Скопировано: $copied - Пропущено: $skipped - Ошибок: $failed';
  }

  @override
  String get syncLastPlan => 'Последняя оценка';

  @override
  String get syncDeleteConfirmTitle => 'Удалить исходные файлы?';

  @override
  String get syncDeleteConfirmBody =>
      'Исходные файлы удаляются только после того, как каждый результат пройдёт проверку. Это нельзя отменить.';

  @override
  String get syncDeleteConfirmAction => 'Удалить исходники';

  @override
  String get cancel => 'Отмена';

  @override
  String get close => 'Закрыть';
}
