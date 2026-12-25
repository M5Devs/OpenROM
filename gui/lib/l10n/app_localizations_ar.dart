// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Arabic (`ar`).
class AppLocalizationsAr extends AppLocalizations {
  AppLocalizationsAr([String locale = 'ar']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'مجموعة أدوات شاملة لتحويل ROM';

  @override
  String get convertButton => 'تحويل';

  @override
  String convertButtonWithCount(int count) {
    return 'تحويل ($count ملفات)';
  }

  @override
  String get dropZoneHint => 'اسحب ملفات ROM وأفلتها هنا';

  @override
  String get dropZoneSubHint => 'أو انقر للتصفح';

  @override
  String get settingsTitle => 'إعدادات التحويل';

  @override
  String get outputFormat => 'صيغة الإخراج';

  @override
  String get compressionLevel => 'مستوى الضغط';

  @override
  String get compressionNormal => 'عادي';

  @override
  String get compressionHigh => 'مرتفع';

  @override
  String get compressionMax => 'أقصى';

  @override
  String get postProcessing => 'المعالجة اللاحقة';

  @override
  String get verifyAfterConversion => 'التحقق بعد التحويل';

  @override
  String get outputDestination => 'وجهة الإخراج';

  @override
  String get browse => 'تصفح';

  @override
  String get statusWaiting => 'في الانتظار...';

  @override
  String get statusConverting => 'جارٍ التحويل...';

  @override
  String get statusDone => 'تم';

  @override
  String get statusFailed => 'فشل';

  @override
  String get settingsScreen => 'الإعدادات';

  @override
  String get aboutScreen => 'حول';

  @override
  String get themeScreen => 'السمات';

  @override
  String get errorCoreNotFound => 'ملف openrom-core غير موجود في مجلد التطبيق.';

  @override
  String get errorUnsupportedFormat =>
      'لا يمكن تحويل هذه الصيغة إلى صيغة الإخراج المحددة.';

  @override
  String get errorDiskSpace => 'لا توجد مساحة حرة كافية لإتمام هذا التحويل.';

  @override
  String get errorToolFailed =>
      'توقفت أداة التحويل (chdman/maxcso) بشكل غير متوقع.';

  @override
  String get errorConversionFailed => 'توقف التحويل قبل اكتماله.';

  @override
  String get errorFileNotFound => 'تم نقل الملف المصدر أو حذفه.';

  @override
  String get errorOutputDirNotFound => 'مجلد الإخراج المحدد لم يعد موجودًا.';

  @override
  String get errorPermissionDenied =>
      'لا يمكن لـ OpenROM الكتابة في مجلد الإخراج.';

  @override
  String get errorCorruptedFile => 'يبدو أن الملف تالف أو حجمه 0 بايت.';

  @override
  String get errorUnknown => 'حدث خطأ ما. قد يكون هذا خللًا برمجيًا.';

  @override
  String get errorDetailsLabel => 'التفاصيل';

  @override
  String get errorSandboxPermissionTitle => 'مطلوب إذن Flatpak';

  @override
  String get errorSandboxPermission =>
      'لا يمكن لـ OpenROM قراءة هذا المسار داخل بيئة Flatpak المعزولة. امنح الوصول إلى هذا المجلد في Flatseal ثم حاول مجددًا.';

  @override
  String get errorSandboxPermissionActionLabel => 'فتح Flatseal';

  @override
  String get retryButton => 'إعادة المحاولة';

  @override
  String get closeButton => 'إغلاق';

  @override
  String get reportBugButton => 'الإبلاغ عن خلل';

  @override
  String get clearQueue => 'مسح قائمة الانتظار';

  @override
  String get removeFile => 'إزالة';

  @override
  String get openOutputFolder => 'فتح مجلد الإخراج';

  @override
  String get patcherTitle => 'أداة تطبيق باتش ROM';

  @override
  String get patcherRomFile => 'ملف ROM';

  @override
  String get patcherPatchFile => 'ملف الباتش';

  @override
  String get patcherOutputFile => 'ملف الإخراج';

  @override
  String get patcherSameFolder => 'المجلد نفسه الذي يحتوي ROM';

  @override
  String get patcherIgnoreChecksum => 'تجاهل أخطاء المجموع الاختباري';

  @override
  String get patcherApplyButton => 'تطبيق الباتش';

  @override
  String get patcherSuccess => 'تم تطبيق الباتش بنجاح!';

  @override
  String get patcherFormat => 'الصيغة';

  @override
  String get patcherChecksumPassed => 'ناجح';

  @override
  String get patcherChecksumSkipped => 'تم التخطي';

  @override
  String get patcherQueueTab => 'قائمة الباتشات';

  @override
  String get patcherQueueAddPatch => 'إضافة باتش';

  @override
  String get patcherQueueEmpty => 'أضف باتشات لتطبيقها بالترتيب.';

  @override
  String get patcherQueueApplyButton => 'تطبيق القائمة';

  @override
  String patcherQueueSuccess(int count) {
    return 'تم تطبيق $count باتشات';
  }

  @override
  String get patcherQueueRemove => 'إزالة';

  @override
  String get patcherQueueMoveUp => 'نقل لأعلى';

  @override
  String get patcherQueueMoveDown => 'نقل لأسفل';

  @override
  String get patcherQueueOverwrite => 'الكتابة فوق ROM الأصلي';

  @override
  String get patcherDropHint => 'أفلت ملفات ROM والباتش هنا';

  @override
  String get toolsTitle => 'الأدوات';

  @override
  String get compressorTitle => 'ضاغط ROM';

  @override
  String get compressorAddFiles => 'إضافة ملفات';

  @override
  String get compressorAddFolder => 'إضافة مجلد';

  @override
  String get compressorOutputFormat => 'صيغة الإخراج';

  @override
  String get compressorLevel => 'مستوى الضغط';

  @override
  String get compressorLevelFast => 'سريع';

  @override
  String get compressorLevelNormal => 'عادي';

  @override
  String get compressorLevelUltra => 'فائق';

  @override
  String get compressorDeleteSource => 'حذف الملف المصدر بعد الانتهاء';

  @override
  String get compressorSameFolder => 'المجلد نفسه الذي يحتوي المصدر';

  @override
  String compressorButton(int count) {
    return 'ضغط ($count ملفات)';
  }

  @override
  String get compressorSkipped => 'تم التخطي (مضغوط مسبقًا)';

  @override
  String get m3uTitle => 'منشئ M3U';

  @override
  String get m3uDropHint => 'أفلت ملفات القرص هنا';

  @override
  String get m3uOutputLabel => 'مجلد الإخراج';

  @override
  String get m3uButton => 'إنشاء M3U';

  @override
  String m3uSuccess(String filename) {
    return 'تم الإنشاء: $filename';
  }

  @override
  String get cueGeneratorTitle => 'منشئ CUE';

  @override
  String get cueGeneratorBinFile => 'ملف BIN';

  @override
  String get cueGeneratorDetectedMode => 'الوضع المكتشف';

  @override
  String get cueGeneratorButton => 'إنشاء CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'تم الإنشاء: $filename';
  }

  @override
  String get binMergerTitle => 'دمج ملفات BIN';

  @override
  String get binMergerCueFile => 'ملف CUE (متعدد المسارات)';

  @override
  String binMergerDetected(int count) {
    return 'تم اكتشاف: $count ملفات BIN';
  }

  @override
  String get binMergerButton => 'دمج ملفات BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'تم الدمج: $filename';
  }

  @override
  String get headerRemoverTitle => 'إزالة الترويسة';

  @override
  String get headerRemoverSystem => 'النظام';

  @override
  String get headerRemoverFound => 'تم العثور على ترويسة';

  @override
  String get headerRemoverNotFound => 'لم يتم العثور على ترويسة';

  @override
  String get headerRemoverConfidence => 'درجة الثقة';

  @override
  String get headerRemoverBackup => 'الاحتفاظ بنسخة احتياطية (.bak)';

  @override
  String get headerRemoverButton => 'إزالة الترويسة';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM نظيف: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'لم يتم اكتشاف ترويسة ناسخ.';

  @override
  String get onlineFeaturesSection => 'الميزات عبر الإنترنت';

  @override
  String get onlineFeaturesSub =>
      'جميع الميزات اختيارية. لا تُجمع أي بيانات دون موافقتك.';

  @override
  String get autoUpdateTitle => 'التحقق من التحديثات تلقائيًا';

  @override
  String get autoUpdateSub =>
      'يتحقق من GitHub عند بدء التشغيل بحثًا عن إصدار أحدث';

  @override
  String get autoUpdateCheckNow => 'التحقق الآن';

  @override
  String autoUpdateUpToDate(String version) {
    return 'أنت تستخدم أحدث إصدار ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'تحديث متاح: v$version';
  }

  @override
  String get autoUpdateDownload => 'تنزيل';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'تفعيل التحقق من تجزئة RetroAchievements';

  @override
  String get raEnabledSub => 'يتحقق من دعم ROM قبل التحميل';

  @override
  String get raUsername => 'اسم المستخدم';

  @override
  String get raApiKey => 'مفتاح API';

  @override
  String get raApiKeyHint =>
      'احصل على مفتاحك من retroachievements.org/settings';

  @override
  String get raHashChecking => 'جارٍ التحقق من التجزئة...';

  @override
  String raHashFound(String title, int count) {
    return '✅ مدعوم — $title ($count إنجازات)';
  }

  @override
  String get raHashNotFound => '⚠️ غير موجود في RetroAchievements';

  @override
  String get raSaveCredentials => 'حفظ';

  @override
  String get navPatch => 'باتش';

  @override
  String get navTools => 'الأدوات';

  @override
  String get navPlugins => 'الإضافات';

  @override
  String get mediaTypeTitle => 'نوع وسائط غير معروف';

  @override
  String mediaTypeBody(String file) {
    return 'نوع الوسائط غير معروف: هل هذه اللعبة قرص CD أم DVD؟\n\nالملف: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'إلغاء';

  @override
  String get commonOk => 'موافق';

  @override
  String get commonAdd => 'إضافة';

  @override
  String get commonDone => 'تم';

  @override
  String get commonApply => 'تطبيق';

  @override
  String get commonRemove => 'إزالة';

  @override
  String get commonInstall => 'تثبيت';

  @override
  String get pluginsTabInstalled => 'الإضافات المثبتة 📦';

  @override
  String get pluginsTabStore => 'متجر الإضافات 🌐🛒';

  @override
  String get pluginsTabStudio => 'إنشاء / الاستوديو 🛠️';

  @override
  String get pluginsDropTitle => 'أفلت أرشيف ‎.orplug هنا';

  @override
  String get pluginsDropSubtitle => 'ثبّت أدوات ROM وامتدادات وصيغ مخصصة';

  @override
  String get pluginsBrowse => 'تصفح ملف ‎.orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'الإضافات المثبتة ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'لا توجد إضافات مثبتة بعد';

  @override
  String get pluginsEmptyBody =>
      'أفلت حزمة ‎.orplug أعلاه أو استكشف إضافات المجتمع في المتجر.';

  @override
  String get pluginsUninstall => 'إزالة التثبيت';

  @override
  String get pluginsUninstallTitle => 'إزالة تثبيت الإضافة';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'هل أنت متأكد من إزالة تثبيت \"$name\" ($id)؟';
  }

  @override
  String get pluginsInstallFailed => 'فشل التثبيت';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name مثبتة بالفعل';
  }

  @override
  String pluginsInstalledToast(String name) {
    return 'تم تثبيت $name';
  }

  @override
  String get storeTitle => 'سوق الإضافات';

  @override
  String get storeRefresh => 'تحديث الكتالوج';

  @override
  String get storeSubtitleLive =>
      'إضافات رسمية ومن المجتمع، تُقدَّم مباشرة من المتجر.';

  @override
  String get storeSubtitleCached =>
      'يتم عرض آخر كتالوج مخزن مؤقتًا. أعد الاتصال للتحديث.';

  @override
  String get storeBadgeLive => 'مباشر';

  @override
  String get storeBadgeOffline => 'دون اتصال';

  @override
  String get storeSearchHint => 'ابحث عن إضافات أو ناشرين أو مسارات…';

  @override
  String get storeAll => 'الكل';

  @override
  String get storeOfflineTitle => 'ROMéo غير متصل';

  @override
  String get storeEmptyTitle => 'لم تُنشر أي إضافات بعد';

  @override
  String get storeNoMatchTitle => 'لا توجد إضافات تطابق عوامل التصفية';

  @override
  String get storeOfflineBody =>
      'تعذّر الوصول إلى المتجر ولا توجد نسخة مخزنة. تحقق من اتصالك ثم حدّث.';

  @override
  String get storeEmptyBody =>
      'تحقق مرة أخرى قريبًا — تُضاف إضافات جديدة باستمرار.';

  @override
  String get storeNoMatchBody => 'جرّب كلمة بحث أو فئة أخرى.';

  @override
  String get storeVerifiedPublisher => 'ناشر موثّق';

  @override
  String get storeInstalled => 'مثبتة';

  @override
  String storeByPublisher(String name) {
    return 'بواسطة $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'النواة ≥ $version';
  }

  @override
  String get deepLinkTitle => 'تثبيت إضافة من رابط؟';

  @override
  String get deepLinkBody =>
      'يريد رابط ‎openrom:// تثبيت إضافة. راجعه قبل المتابعة.';

  @override
  String get deepLinkPlugin => 'الإضافة';

  @override
  String get deepLinkId => 'المعرّف';

  @override
  String get deepLinkVersion => 'الإصدار';

  @override
  String get deepLinkPublisher => 'الناشر';

  @override
  String get deepLinkCategory => 'الفئة';

  @override
  String get deepLinkRequiresCore => 'يتطلب النواة';

  @override
  String get deepLinkVerified =>
      'يتم التحقق من التنزيل مقابل SHA-256 المنشور قبل التثبيت.';

  @override
  String get deepLinkNotFoundTitle => 'الإضافة غير موجودة';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'لم يتم العثور على إضافة بالمعرّف \"$id\" في كتالوج المتجر.';
  }

  @override
  String get studioTitle => 'استوديو إنشاء ‎.orplug المرئي';

  @override
  String get studioIntro => 'ابدأ إضافة جديدة أو افتح مجلد مشروع موجود.';

  @override
  String get studioNew => 'جديد';

  @override
  String get studioOpen => 'فتح';

  @override
  String get studioRescan => 'إعادة فحص المشروع';

  @override
  String get studioIdentity => 'الهوية';

  @override
  String get studioPluginId => 'معرّف الإضافة';

  @override
  String get studioDisplayName => 'الاسم المعروض';

  @override
  String get studioVersion => 'الإصدار (SemVer)';

  @override
  String get studioMinCore => 'الحد الأدنى لإصدار النواة';

  @override
  String get studioCategory => 'الفئة';

  @override
  String get studioPublisher => 'الناشر';

  @override
  String get studioPublisherId => 'معرّف الناشر';

  @override
  String get studioPublisherName => 'اسم الناشر';

  @override
  String get studioVerified => 'موثّق';

  @override
  String get studioVerifiedTip =>
      'يحصل الناشرون الموثّقون على علامة التحقق الزرقاء في المتجر';

  @override
  String get studioDescriptionRoutes => 'الوصف والمسارات';

  @override
  String get studioDescription => 'الوصف';

  @override
  String get studioRouteHint => 'أضف مسارًا (مثال: ISO -> WUA)';

  @override
  String get studioNoRoutes => 'لا توجد مسارات بعد.';

  @override
  String get studioBinaries => 'الملفات التنفيذية';

  @override
  String get studioBinariesHelp =>
      'أرفق ملفًا تنفيذيًا واحدًا لكل منصة. تُحسب تجزئات SHA-256 تلقائيًا عند الحفظ أو البناء.';

  @override
  String get studioNotSet => 'غير محدد';

  @override
  String get studioReplace => 'استبدال';

  @override
  String get studioExecutionArgs => 'وسائط التنفيذ';

  @override
  String get studioPlaceholders =>
      'العناصر النائبة: bin (الملف التنفيذي) · in (الإدخال) · out (الإخراج) · outdir (مجلد الإخراج) · cue (ملف CUE)';

  @override
  String get studioArgsTemplate => 'قالب الوسائط';

  @override
  String get studioBuild => 'بناء';

  @override
  String get studioSaveManifest => 'حفظ البيان';

  @override
  String get studioValidate => 'تحقق';

  @override
  String get studioBuildPackage => 'بناء ‎.orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'آخر بناء: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'نسخ JSON الخاص بالمتجر';

  @override
  String get studioMarketplaceCopied => 'تم نسخ JSON الخاص بالمتجر';

  @override
  String get studioManifestValid => 'البيان صالح';

  @override
  String get studioValidationIssues => 'مشكلات التحقق';

  @override
  String get studioBuiltTitle => 'تم بناء ‎.orplug';

  @override
  String get studioArchive => 'الأرشيف';

  @override
  String get studioSize => 'الحجم';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes بايت';
  }

  @override
  String get studioMarketplaceEntry => 'إدخال المتجر (الصقه في كتالوج المتجر):';

  @override
  String get studioCopyJson => 'نسخ JSON';

  @override
  String get studioNewProjectTitle => 'اختر مكان إنشاء الإضافة';

  @override
  String get studioOpenProjectTitle => 'اختر مجلد مشروع الإضافة';

  @override
  String get studioDefaultName => 'أداتي';

  @override
  String get themeEditorTitle => 'محرر السمات';

  @override
  String get themeThemeName => 'اسم السمة';

  @override
  String get themePickWallpaper => 'اختر خلفية (GIF أو PNG أو JPG أو WebP)';

  @override
  String get themePickDropzone => 'اختر رسمًا لمنطقة الإفلات (GIF أو PNG)';

  @override
  String get themePickFont => 'اختر خطًا للواجهة (TTF أو OTF)';

  @override
  String get themeImportSkinBundle => 'استيراد حزمة ‎.orskin';

  @override
  String get themeExportSkinBundle => 'تصدير حزمة ‎.orskin';

  @override
  String get themeImportShort => 'استيراد ‎.orskin';

  @override
  String get themeExportShort => 'تصدير ‎.orskin';

  @override
  String themeImportFailed(String error) {
    return 'فشل الاستيراد: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'فشل التصدير: $error';
  }

  @override
  String themeImported(String name) {
    return 'تم استيراد السمة \"$name\"';
  }

  @override
  String themeExported(String path) {
    return 'تم التصدير إلى $path';
  }

  @override
  String get themePickColor => 'اختر لونًا';

  @override
  String get themeHue => 'تدرّج اللون';

  @override
  String get themeSaturation => 'التشبع';

  @override
  String get themeValue => 'السطوع';

  @override
  String get themeColors => 'الألوان';

  @override
  String get themeBackground => 'الخلفية';

  @override
  String get themeSurface => 'السطح';

  @override
  String get themeAccent => 'اللون المميز';

  @override
  String get themeTextPrimary => 'النص الأساسي';

  @override
  String get themeTextSecondary => 'النص الثانوي';

  @override
  String get themeSidebarBg => 'خلفية الشريط الجانبي';

  @override
  String get themeCardBg => 'خلفية البطاقة';

  @override
  String get themeTerminalBg => 'خلفية الطرفية';

  @override
  String get themeTerminalText => 'نص الطرفية';

  @override
  String get themeGeometry => 'هندسة السمة والخلفية';

  @override
  String get themeCornerRadius => 'نصف قطر الزوايا';

  @override
  String get themeWallpaperOpacity => 'عتامة الخلفية';

  @override
  String get themeWallpaperBlur => 'تمويه الخلفية';

  @override
  String get themeChooseWallpaper => 'اختيار الخلفية';

  @override
  String get themeChooseDropzone => 'اختيار منطقة الإفلات';

  @override
  String get themeChooseFont => 'اختيار الخط';

  @override
  String get themeSidebarTabs => 'علامات تبويب الشريط الجانبي';

  @override
  String get themeSidebarTabsHelp =>
      'ألغِ تحديد علامة تبويب لإخفائها من الشريط الجانبي والتنقل.';

  @override
  String get themeSaveTheme => 'حفظ السمة';

  @override
  String get themeLivePreview => 'معاينة مباشرة';

  @override
  String get settingsLanguage => 'اللغة';

  @override
  String get settingsAudioCodec => 'ترميز صوت CD (CHD)';

  @override
  String get settingsCodecFlac => 'بلا فقد (FLAC) - موصى به';

  @override
  String get settingsCodecVorbis => 'أقصى ضغط (Vorbis)';

  @override
  String get settingsVerifySub =>
      'يشغّل chdman verify على ملفات CHD المنشأة حديثًا';

  @override
  String get settingsSameFolder => 'المجلد نفسه الذي يحتوي الملف المصدر';

  @override
  String get settingsSelectDir => 'اختر مجلدًا...';

  @override
  String get settingsThemeSystem => 'النظام';

  @override
  String get settingsThemeLight => 'فاتح';

  @override
  String get settingsThemeDark => 'داكن';

  @override
  String get settingsUpdateError => 'خطأ في التحقق من التحديثات';

  @override
  String get settingsRaSaved => 'تم حفظ بيانات اعتماد RetroAchievements';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'تفعيل البحث عن التجزئة عبر Hasheous';

  @override
  String get settingsHasheousSub =>
      'يتعرّف على الألعاب بإرسال SHA-1 الخاص بـ ROM إلى hasheous.org. معطّل افتراضيًا؛ يُرسل تجزئة ملفك فقط.';

  @override
  String get batchTitle => 'اكتملت الدفعة! 🎉';

  @override
  String batchSaved(String amount) {
    return 'لقد وفّرت $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'ألعاب',
      one: 'لعبة',
    );
    return '(تقليل بنسبة $percent) عبر $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'ملفات',
      one: 'ملف',
    );
    return 'تمت معالجة $count $_temp0 بنجاح!';
  }

  @override
  String get batchAwesome => 'رائع!';

  @override
  String get hasheousUnknown => 'عنوان غير معروف';

  @override
  String hasheousMore(int count) {
    return '+ $count أخرى';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'موثّق في $source';
  }

  @override
  String get hasheousNoMatch =>
      'لم يتم العثور على تطابق في قواعد بيانات الحفظ.';

  @override
  String get toolsTabCue => 'محرر CUE';

  @override
  String get toolsTabRenamer => 'إعادة تسمية ROM';

  @override
  String get toolsTab1g1r => 'منظّف 1G1R';

  @override
  String get toolsTabHasher => 'أداة تجزئة ROM';

  @override
  String get toolsWatchTitle => 'مراقبة المجلد';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'احسب CRC32 وMD5 وSHA-1 وSHA-256 في تمريرة واحدة متدفقة.';

  @override
  String get toolsHasherDrop => 'اسحب ROM وأفلته هنا، أو انقر للتصفح';

  @override
  String get toolsChooseFile => 'اختيار ملف';

  @override
  String get toolsComputeHashes => 'حساب التجزئات';

  @override
  String get toolsResults => 'النتائج';

  @override
  String get toolsCopyAll => 'نسخ الكل';

  @override
  String get toolsFileSize => 'حجم الملف';

  @override
  String get toolsIdentifying => 'جارٍ التعريف…';

  @override
  String get toolsIdentifyGame => 'تعريف اللعبة (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'يرسل SHA-1 الخاص بالملف إلى hasheous.org. فعّله من الإعدادات ← الميزات عبر الإنترنت.';

  @override
  String get toolsWatchStopped => 'تم إيقاف المراقبة.';

  @override
  String get toolsWatchNeedFolders => 'اختر مجلد إدخال ومجلد إخراج أولًا.';

  @override
  String get toolsChooseFolder => 'اختر مجلدًا…';

  @override
  String get toolsWatchIntro =>
      'حوّل ملفات ROM تلقائيًا عند وصولها إلى المجلد.';

  @override
  String get toolsInputFolder => 'مجلد الإدخال';

  @override
  String get toolsOutputFolder => 'مجلد الإخراج';

  @override
  String get toolsTargetFormat => 'الصيغة الهدف';

  @override
  String get toolsDeleteSource => 'حذف المصدر بعد التحويل';

  @override
  String get toolsStopWatching => 'إيقاف المراقبة';

  @override
  String get toolsStartWatching => 'بدء المراقبة';

  @override
  String get toolsActive => 'نشط';

  @override
  String get toolsLiveLog => 'السجل المباشر';

  @override
  String get toolsNoActivity => 'لا يوجد نشاط بعد.';

  @override
  String themeSaved(String name) {
    return 'تم حفظ السمة \"$name\"!';
  }

  @override
  String get toolsClearCompleted => 'مسح المكتمل';

  @override
  String get toolsOpenCue => 'فتح ‎.cue';

  @override
  String get toolsSave => 'حفظ';

  @override
  String get toolsSelectMameDat => 'اختر ملف MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'لم يتم اختيار DAT';

  @override
  String get toolsSelectArcadeRomsFolder => 'اختر مجلد ROM لألعاب الأركيد';

  @override
  String get toolsNoFolderSelected => 'لم يتم اختيار مجلد';

  @override
  String get toolsAuditArcadeCollection => 'تدقيق مجموعة الأركيد';

  @override
  String get toolsArcadeIntro =>
      'دقّق مجموعات ROM للأركيد مقابل MAME XML / Logiqx DAT — يفحص CRC للشرائح وBIOS والتبعيات الأصلية وصور CHD.';

  @override
  String get toolsArcadeManagerTitle => 'مدير الأركيد / MAME';

  @override
  String get toolsAuditingCollection => 'جارٍ تدقيق المجموعة…';

  @override
  String toolsAuditFailed(String error) {
    return 'فشل التدقيق: $error';
  }

  @override
  String get toolsSelectFolder => 'اختيار مجلد';

  @override
  String get toolsImportDat => 'استيراد DAT';

  @override
  String get toolsRomCollectionFolder => 'مجلد مجموعة ROM';

  @override
  String get toolsDatLibrary => 'مكتبة DAT';

  @override
  String get toolsRomFolder => 'مجلد ROM';

  @override
  String get toolsScan => 'فحص';

  @override
  String get toolsDryRun => 'تشغيل تجريبي';

  @override
  String get toolsDryRunPreview => 'تشغيل تجريبي / معاينة';

  @override
  String get toolsNoDatsImported =>
      'لم يتم استيراد أي DAT بعد. استورد ملف DAT من No-Intro أو Redump.';

  @override
  String get toolsRegionPriorityOrder => 'ترتيب أولوية المنطقة';

  @override
  String get toolsDatImported => 'تم استيراد DAT بنجاح';

  @override
  String toolsImportFailed(String error) {
    return 'فشل الاستيراد: $error';
  }

  @override
  String get toolsScanning => 'جارٍ الفحص...';

  @override
  String toolsScanFailed(String error) {
    return 'فشل الفحص: $error';
  }

  @override
  String get toolsSimulating => 'جارٍ المحاكاة...';

  @override
  String get toolsRenaming => 'جارٍ إعادة التسمية...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return 'ستُعاد تسمية $count ملفات (تشغيل تجريبي)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return 'تمت إعادة تسمية $count ملفات بنجاح';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'فشلت إعادة التسمية: $error';
  }

  @override
  String get toolsPreviewRename => 'معاينة إعادة التسمية';

  @override
  String get toolsRename => 'إعادة تسمية';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'النتائج: $matched مطابق · $unmatched غير مطابق';
  }

  @override
  String get toolsMissingChdDisks => 'أقراص CHD المفقودة';

  @override
  String get toolsRequiredChdImage => 'صورة CHD مطلوبة';

  @override
  String get settingsPerformance => 'الأداء';

  @override
  String get settingsSimdMode => 'وضع SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'سرّع إنشاء CHD واستخراجه باستخدام إصدار chdman المحسّن بـ SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'حول وضع SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'يستخدم وضع SIMD إصدار chdman-simd منفصلًا على x86_64. يضيف خط أنابيب ثلاثي المخازن المؤقتة يفك ضغط أجزاء CHD القادمة أثناء تجزئة الجزء الحالي، وتجزئة AVX2 وSHA-NI تُوزَّع وقت التشغيل، وفك ضغط zlib-ng، وضبط FLAC/LZMA. عادةً ما يكون إنشاء CHD واستخراجه أسرع بما يصل إلى ~3x، بينما يبقى ملف ‎.chd الناتج متطابقًا بايتًا ببايت. تستخدم وحدات المعالجة المركزية التي لا تدعم AVX2 أو SHA-NI مسارات SSE2 المحسّنة تلقائيًا. على ARM64، أو عند عدم تثبيت chdman-simd، يعود OpenROM تلقائيًا إلى chdman القياسي.';

  @override
  String get pluginRunAction => 'تشغيل';

  @override
  String get pluginRunning => 'جارٍ التشغيل...';

  @override
  String pluginRunSuccess(String name) {
    return 'اكتملت $name بنجاح';
  }

  @override
  String pluginRunFailed(String error) {
    return 'فشل إجراء الإضافة: $error';
  }

  @override
  String get pluginTrustVerified => 'ناشر موثّق';

  @override
  String get pluginTrustScript =>
      'إضافة نصية — تشغّل تعليمات برمجية على هذا الجهاز';

  @override
  String get pluginTrustUnverified => 'ناشر غير موثّق';

  @override
  String get pluginUiTitle => 'الإضافة';

  @override
  String get pluginUiDescription => 'املأ الحقول وشغّل إجراءً.';

  @override
  String get pluginUiSelectFile => 'اختيار ملف';

  @override
  String get pluginUiSelectFiles => 'اختيار ملفات';

  @override
  String get pluginUiSaveFile => 'اختيار ملف الإخراج';

  @override
  String get pluginUiSelectFolder => 'اختيار مجلد';

  @override
  String get pluginUiOutputDir => 'مجلد الإخراج';

  @override
  String get pluginUiChooseOption => 'اختر خيارًا';

  @override
  String get pluginUiRequired => 'مطلوب';

  @override
  String get pluginUiRun => 'تشغيل الإجراء';

  @override
  String get pluginUiNoUi => 'لا توفر هذه الإضافة واجهة مستخدم.';

  @override
  String get pluginUiRequiredFields => 'املأ الحقول المطلوبة أولًا.';

  @override
  String get pluginUiLog => 'الإخراج';

  @override
  String pluginUiExitCode(int code) {
    return 'رمز الخروج: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'تشغّل هذه الإضافة نصًا برمجيًا خارج بيئة OpenROM المعزولة. شغّل الإضافات التي تثق بها فقط.';

  @override
  String pluginUiUnsupported(String type) {
    return 'عنصر واجهة غير مدعوم: $type';
  }

  @override
  String get patcherOutputNaming => 'اسم الإخراج';

  @override
  String get patcherNamingSuffix => 'لاحقة (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'اسم ملف الباتش';

  @override
  String get patcherArchiveRom => 'أرشفة — يُطبَّق الباتش على ROM في مكانه';

  @override
  String get patcherBatchBuild => 'بناء دفعة';

  @override
  String get patcherBatchHint => 'أنشئ باتشًا واحدًا لكل ROM معدّل';

  @override
  String get patcherBatchModified => 'ملفات ROM المعدّلة';

  @override
  String get patcherBatchAddFiles => 'إضافة ملفات';

  @override
  String get patcherBatchEmpty => 'لم تُضف أي ملفات ROM معدّلة بعد.';

  @override
  String get patcherBatchOutputDir => 'مجلد الإخراج';

  @override
  String get patcherBatchRun => 'بناء الباتشات';

  @override
  String get patcherBatchResults => 'نتائج الدفعة';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'تم البناء: $built • فشل: $failed';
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
  String get presetTitle => 'إعداد مسبق للمحاكي';

  @override
  String get presetNone => 'لا شيء';

  @override
  String get presetNoneDesc => 'استخدم الصيغة المحددة في الإعدادات.';

  @override
  String get presetAuto => 'تلقائي (الأفضل لكل منصة)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'صور أقراص PS2 -> CHD بوضع DVD. ملف واحد لكل لعبة، سريع التصفح في PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'صور أقراص PS1 -> CHD بوضع CD. تحصل الألعاب متعددة الأقراص على قائمة تشغيل M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ملفات ISO للـ PSP -> CSO بكتل 2048 بايت لـ PPSSPP وPS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'صور GameCube وWii -> RVZ (zstd:5). أصغر من ISO مع تحميل سريع.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'أفضل صيغة لكل منصة، تُنسخ إلى مجلدات EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'أفضل صيغة لكل منصة، تُنسخ إلى مجلدات RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'أفضل صيغة لكل منصة، تُنسخ إلى مجلدات Batocera.';

  @override
  String get deleteSourceAfterConversion => 'حذف المصدر بعد التحويل';

  @override
  String get settingsDeleteSourceSub => 'فقط بعد نجاح فحص السلامة.';

  @override
  String get settingsDeleteSourceWarning =>
      'تحذير: تُحذف الملفات المصدر نهائيًا. احتفظ بنسخ احتياطية.';

  @override
  String get syncTitle => 'مزامنة الأجهزة المحمولة';

  @override
  String get syncIntro =>
      'حوّل وانقل الألعاب الناقصة فقط إلى بطاقة SD أو جهاز محمول. يتم تخطي الملفات الهدف الموجودة.';

  @override
  String get syncSourceFolder => 'مجلد المصدر';

  @override
  String get syncTargetFolder => 'المجلد الهدف (بطاقة SD)';

  @override
  String get syncFrontend => 'تخطيط المجلدات';

  @override
  String get syncPreset => 'إعداد مسبق';

  @override
  String get syncFrontendNone => 'مسطح (بدون مجلدات منصات)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'تفضيل إصدارات RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'عند وجود عناوين مكررة، أبقِ الإصدار الذي يتعرف عليه RA.';

  @override
  String get syncVerifyAfter => 'التحقق بعد التحويل';

  @override
  String get syncVerifyAfterSub =>
      'يفحص مخرجات CHD/nintool وبيانات CSO قبل الإنهاء.';

  @override
  String get syncDeleteSource => 'حذف المصدر بعد المزامنة';

  @override
  String get syncDeleteSourceSub => 'فقط بعد نجاح فحص السلامة.';

  @override
  String get syncDeleteSourceWarning =>
      'تحذير: تُحذف الملفات المصدر نهائيًا. احتفظ بنسخ احتياطية.';

  @override
  String get syncEstimate => 'تقدير';

  @override
  String get syncStart => 'بدء المزامنة';

  @override
  String get syncChooseFolders => 'اختر مجلد مصدر ومجلد هدف.';

  @override
  String get syncPlanTitle => 'خطة المزامنة';

  @override
  String syncPlanScanned(String count) {
    return 'الملفات المفحوصة: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'المطلوب: $required - المتاح: $free';
  }

  @override
  String get syncNotEnoughSpace => 'لا توجد مساحة حرة كافية على الهدف.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'تم التحويل: $converted - تم النسخ: $copied - تم التخطي: $skipped - فشل: $failed';
  }

  @override
  String get syncLastPlan => 'آخر تقدير';

  @override
  String get syncDeleteConfirmTitle => 'حذف الملفات المصدر؟';

  @override
  String get syncDeleteConfirmBody =>
      'تُحذف الملفات المصدر فقط بعد اجتياز كل مخرج للتحقق. لا يمكن التراجع عن هذا.';

  @override
  String get syncDeleteConfirmAction => 'حذف المصادر';

  @override
  String get cancel => 'إلغاء';

  @override
  String get close => 'إغلاق';
}
