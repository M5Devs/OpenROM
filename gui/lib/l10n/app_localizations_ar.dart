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
  String get appSubtitle => 'حزمة تحويل ROM الشاملة';

  @override
  String get convertButton => 'تحويل';

  @override
  String convertButtonWithCount(int count) {
    return 'تحويل ($count ملفات)';
  }

  @override
  String get dropZoneHint => 'اسحب وافلت ملفات ROM هنا';

  @override
  String get dropZoneSubHint => 'أو اضغط للتصفح';

  @override
  String get settingsTitle => 'إعدادات التحويل';

  @override
  String get outputFormat => 'صيغة الإخراج';

  @override
  String get compressionLevel => 'مستوى الضغط';

  @override
  String get compressionNormal => 'عادي';

  @override
  String get compressionHigh => 'عالي';

  @override
  String get compressionMax => 'أقصى ضغط';

  @override
  String get postProcessing => 'معالجة بعد التحويل';

  @override
  String get verifyAfterConversion => 'التحقق بعد التحويل';

  @override
  String get outputDestination => 'وجهة الإخراج';

  @override
  String get browse => 'تصفح';

  @override
  String get statusWaiting => 'في الانتظار...';

  @override
  String get statusConverting => 'جاري التحويل...';

  @override
  String get statusDone => 'تم';

  @override
  String get statusFailed => 'فشل';

  @override
  String get settingsScreen => 'الإعدادات';

  @override
  String get aboutScreen => 'عن التطبيق';

  @override
  String get themeScreen => 'المظاهر';

  @override
  String get errorCoreNotFound =>
      'لم يتم العثور على openrom-core. يرجى إعادة تنزيل الملف المضغوط الكامل.';

  @override
  String get errorUnsupportedFormat => 'صيغة الملف هذه غير مدعومة.';

  @override
  String get errorDiskSpace => 'لا توجد مساحة كافية على القرص لهذا التحويل.';

  @override
  String get errorToolFailed =>
      'تعطلت أداة التحويل (chdman/maxcso) بشكل غير متوقع.';

  @override
  String get errorConversionFailed => 'فشل التحويل. قد يكون ملف ROM تالفًا.';

  @override
  String get errorFileNotFound => 'الملف المدخل تم نقله أو حذفه.';

  @override
  String get errorOutputDirNotFound => 'مجلد الإخراج المحدد لم يعد موجوداً.';

  @override
  String get errorPermissionDenied =>
      'لا يملك OpenROM أذونات الكتابة في مجلد الإخراج.';

  @override
  String get errorCorruptedFile => 'يبدو أن الملف تالف أو بحجم 0 بايت.';

  @override
  String get errorUnknown => 'حدث خطأ غير متوقع.';

  @override
  String get errorDetailsLabel => 'التفاصيل';

  @override
  String get errorSandboxPermissionTitle => 'إذن Flatpak مطلوب';

  @override
  String get errorSandboxPermission =>
      'لا يستطيع OpenROM قراءة هذا المسار داخل بيئة Flatpak المعزولة. امنح الوصول إلى هذا المجلد في Flatseal ثم حاول مرة أخرى.';

  @override
  String get errorSandboxPermissionActionLabel => 'فتح Flatseal';

  @override
  String get retryButton => 'إعادة المحاولة';

  @override
  String get closeButton => 'إغلاق';

  @override
  String get reportBugButton => 'الإبلاغ عن خطأ';

  @override
  String get clearQueue => 'مسح قائمة الانتظار';

  @override
  String get removeFile => 'إزالة';

  @override
  String get openOutputFolder => 'فتح مجلد الإخراج';

  @override
  String get patcherTitle => 'مطبق التصحيحات';

  @override
  String get patcherRomFile => 'ملف الـ ROM';

  @override
  String get patcherPatchFile => 'ملف التصحيح';

  @override
  String get patcherOutputFile => 'ملف الإخراج';

  @override
  String get patcherSameFolder => 'نفس مجلد الـ ROM';

  @override
  String get patcherIgnoreChecksum => 'تجاهل أخطاء المجموع الخانتين (Checksum)';

  @override
  String get patcherApplyButton => 'تطبيق التصحيح';

  @override
  String get patcherSuccess => 'تم تطبيق التصحيح بنجاح!';

  @override
  String get patcherFormat => 'الصيغة';

  @override
  String get patcherChecksumPassed => 'تم الاجتياز';

  @override
  String get patcherChecksumSkipped => 'تم التخطي';

  @override
  String get patcherQueueTab => 'قائمة التصحيحات';

  @override
  String get patcherQueueAddPatch => 'إضافة تصحيح';

  @override
  String get patcherQueueEmpty => 'أضف التصحيحات لتطبيقها بالترتيب.';

  @override
  String get patcherQueueApplyButton => 'تطبيق القائمة';

  @override
  String patcherQueueSuccess(int count) {
    return 'تم تطبيق $count من التصحيحات';
  }

  @override
  String get patcherQueueRemove => 'إزالة';

  @override
  String get patcherQueueMoveUp => 'أعلى';

  @override
  String get patcherQueueMoveDown => 'أسفل';

  @override
  String get patcherQueueOverwrite => 'الكتابة فوق ROM المصدر';

  @override
  String get patcherDropHint => 'اسحب وأسقط ملفات الـ ROM والتصحيح هنا';

  @override
  String get toolsTitle => 'الأدوات';

  @override
  String get compressorTitle => 'ضاغط ROM';

  @override
  String get compressorAddFiles => 'إضافة ملفات';

  @override
  String get compressorAddFolder => 'إضافة مجلد';

  @override
  String get compressorOutputFormat => 'تنسيق الإخراج';

  @override
  String get compressorLevel => 'مستوى الضغط';

  @override
  String get compressorLevelFast => 'سريع';

  @override
  String get compressorLevelNormal => 'عادي';

  @override
  String get compressorLevelUltra => 'فائق';

  @override
  String get compressorDeleteSource => 'حذف المصدر بعد الانتهاء';

  @override
  String get compressorSameFolder => 'نفس مجلد المصدر';

  @override
  String compressorButton(int count) {
    return 'ضغط ($count ملفات)';
  }

  @override
  String get compressorSkipped => 'تم التخطي (مضغوط بالفعل)';

  @override
  String get m3uTitle => 'مولد قائمة M3U';

  @override
  String get m3uDropHint => 'أفلت ملفات الأقراص هنا';

  @override
  String get m3uOutputLabel => 'مجلد الإخراج';

  @override
  String get m3uButton => 'إنشاء M3U';

  @override
  String m3uSuccess(String filename) {
    return 'تم الإنشاء: $filename';
  }

  @override
  String get cueGeneratorTitle => 'مولد CUE';

  @override
  String get cueGeneratorBinFile => 'ملف BIN';

  @override
  String get cueGeneratorDetectedMode => 'النمط المكتشف';

  @override
  String get cueGeneratorButton => 'إنشاء CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'تم الإنشاء: $filename';
  }

  @override
  String get binMergerTitle => 'دمج BIN';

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
  String get headerRemoverTitle => 'مزيل الترويسة';

  @override
  String get headerRemoverSystem => 'النظام';

  @override
  String get headerRemoverFound => 'تم العثور على ترويسة';

  @override
  String get headerRemoverNotFound => 'لم يتم العثور على ترويسة';

  @override
  String get headerRemoverConfidence => 'مستوى الثقة';

  @override
  String get headerRemoverBackup => 'الاحتفاظ بنسخة احتياطية (.bak)';

  @override
  String get headerRemoverButton => 'إزالة الترويسة';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM نظيف: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'لم يتم اكتشاف ترويسة ناسخة.';

  @override
  String get onlineFeaturesSection => 'الميزات الإلكترونية';

  @override
  String get onlineFeaturesSub =>
      'جميع الميزات اختيارية. لا يتم جمع أي بيانات بدون موافقتك.';

  @override
  String get autoUpdateTitle => 'التحقق من التحديثات تلقائياً';

  @override
  String get autoUpdateSub =>
      'يتحقق من GitHub عند بدء التشغيل للكشف عن إصدار أحدث';

  @override
  String get autoUpdateCheckNow => 'تحقق الآن';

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
  String get raEnabledTitle => 'تفعيل فحص hash لـ RetroAchievements';

  @override
  String get raEnabledSub => 'يتحقق من دعم ROM قبل تحميله';

  @override
  String get raUsername => 'اسم المستخدم';

  @override
  String get raApiKey => 'مفتاح API';

  @override
  String get raApiKeyHint =>
      'احصل على مفتاحك من retroachievements.org/settings';

  @override
  String get raHashChecking => 'جارٍ فحص الـ hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ مدعوم — $title ($count إنجاز)';
  }

  @override
  String get raHashNotFound => '⚠️ غير موجود على RetroAchievements';

  @override
  String get raSaveCredentials => 'حفظ';

  @override
  String get navPatch => 'تصحيح';

  @override
  String get navTools => 'الأدوات';

  @override
  String get navPlugins => 'الإضافات';

  @override
  String get mediaTypeTitle => 'نوع وسيط غير معروف';

  @override
  String mediaTypeBody(String file) {
    return 'نوع وسيط غير معروف: هل هذه اللعبة قرص CD أم DVD؟\n\nالملف: $file';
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
  String get pluginsTabInstalled => 'الإضافات المثبّتة 📦';

  @override
  String get pluginsTabStore => 'متجر الإضافات 🌐🛒';

  @override
  String get pluginsTabStudio => 'إنشاء / الاستوديو 🛠️';

  @override
  String get pluginsDropTitle => 'اسحب وأفلت أرشيف .orplug هنا';

  @override
  String get pluginsDropSubtitle => 'ثبّت أدوات ROM وإضافات وتنسيقات مخصصة';

  @override
  String get pluginsBrowse => 'استعراض ملف .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'الإضافات المثبّتة ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'لم يتم تثبيت أي إضافات بعد';

  @override
  String get pluginsEmptyBody =>
      'أفلت حزمة .orplug أعلاه أو استكشف إضافات المجتمع في المتجر.';

  @override
  String get pluginsUninstall => 'إلغاء التثبيت';

  @override
  String get pluginsUninstallTitle => 'إلغاء تثبيت الإضافة';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'هل أنت متأكد من إلغاء تثبيت \"$name\" ($id)؟';
  }

  @override
  String get pluginsInstallFailed => 'فشل التثبيت';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name مثبّتة بالفعل';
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
      'إضافات رسمية ومجتمعية تُقدَّم مباشرةً من المتجر.';

  @override
  String get storeSubtitleCached =>
      'يُعرض آخر كتالوج مخزّن مؤقتًا. أعد الاتصال للتحديث.';

  @override
  String get storeBadgeLive => 'مباشر';

  @override
  String get storeBadgeOffline => 'غير متصل';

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
      'تعذّر الوصول إلى المتجر ولا توجد نسخة مخزّنة. تحقق من اتصالك وحدّث.';

  @override
  String get storeEmptyBody => 'عد قريبًا — تُضاف إضافات جديدة باستمرار.';

  @override
  String get storeNoMatchBody => 'جرّب مصطلح بحث أو فئة مختلفة.';

  @override
  String get storeVerifiedPublisher => 'ناشر موثّق';

  @override
  String get storeInstalled => 'مثبّتة';

  @override
  String storeByPublisher(String name) {
    return 'بواسطة $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'النواة ≥ $version';
  }

  @override
  String get deepLinkTitle => 'تثبيت الإضافة من الرابط؟';

  @override
  String get deepLinkBody =>
      'يريد رابط openrom:// تثبيت إضافة. راجعه قبل المتابعة.';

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
  String get studioTitle => 'استوديو إنشاء .orplug المرئي';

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
  String get studioRouteHint => 'إضافة مسار (مثال: ISO -> WUA)';

  @override
  String get studioNoRoutes => 'لا توجد مسارات بعد.';

  @override
  String get studioBinaries => 'الملفات الثنائية';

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
      'العناصر النائبة: bin (الملف التنفيذي) · in (الإدخال) · out (الإخراج) · outdir (مجلد الإخراج) · cue (ورقة CUE)';

  @override
  String get studioArgsTemplate => 'قالب الوسائط';

  @override
  String get studioBuild => 'بناء';

  @override
  String get studioSaveManifest => 'حفظ البيان';

  @override
  String get studioValidate => 'تحقق';

  @override
  String get studioBuildPackage => 'بناء .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'آخر بناء: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'نسخ JSON السوق';

  @override
  String get studioMarketplaceCopied => 'تم نسخ JSON السوق';

  @override
  String get studioManifestValid => 'البيان صالح';

  @override
  String get studioValidationIssues => 'مشكلات التحقق';

  @override
  String get studioBuiltTitle => 'تم بناء .orplug';

  @override
  String get studioArchive => 'الأرشيف';

  @override
  String get studioSize => 'الحجم';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes بايت';
  }

  @override
  String get studioMarketplaceEntry => 'مدخل السوق (الصقه في كتالوج المتجر):';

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
  String get themePickFont => 'اختر خط الواجهة (TTF أو OTF)';

  @override
  String get themeImportSkinBundle => 'استيراد حزمة .orskin';

  @override
  String get themeExportSkinBundle => 'تصدير حزمة .orskin';

  @override
  String get themeImportShort => 'استيراد .orskin';

  @override
  String get themeExportShort => 'تصدير .orskin';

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
    return 'تم استيراد المظهر \"$name\"';
  }

  @override
  String themeExported(String path) {
    return 'تم التصدير إلى $path';
  }

  @override
  String get themePickColor => 'اختيار اللون';

  @override
  String get themeHue => 'تدرّج اللون';

  @override
  String get themeSaturation => 'التشبّع';

  @override
  String get themeValue => 'القيمة';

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
  String get themeCardBg => 'خلفية البطاقات';

  @override
  String get themeTerminalBg => 'خلفية الطرفية';

  @override
  String get themeTerminalText => 'نص الطرفية';

  @override
  String get themeGeometry => 'هندسة المظهر والخلفية';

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
  String get settingsSameFolder => 'نفس مجلد الملف المصدر';

  @override
  String get settingsSelectDir => 'اختيار مجلد...';

  @override
  String get settingsThemeSystem => 'النظام';

  @override
  String get settingsThemeLight => 'فاتح';

  @override
  String get settingsThemeDark => 'داكن';

  @override
  String get settingsUpdateError => 'خطأ أثناء التحقق من التحديثات';

  @override
  String get settingsRaSaved => 'تم حفظ بيانات اعتماد RetroAchievements';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'تفعيل البحث عن التجزئة في Hasheous';

  @override
  String get settingsHasheousSub =>
      'يتعرّف على الألعاب بإرسال SHA-1 للعبة ROM إلى hasheous.org. معطّل افتراضيًا؛ يُرسل تجزئة الملف فقط.';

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
    return '(تخفيض بنسبة $percent) عبر $count $_temp0!';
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
    return 'تم التحقق في $source';
  }

  @override
  String get hasheousNoMatch =>
      'لم يتم العثور على تطابق في قواعد بيانات الحفظ.';

  @override
  String get toolsTabCue => 'محرر CUE';

  @override
  String get toolsTabRenamer => 'معيد تسمية ROM';

  @override
  String get toolsTab1g1r => 'منظّف 1G1R';

  @override
  String get toolsTabHasher => 'حاسب تجزئة ROM';

  @override
  String get toolsWatchTitle => 'مراقبة المجلد';

  @override
  String get toolsArcadeTitle => 'الأركيد / MAME';

  @override
  String get toolsHasherIntro =>
      'احسب CRC32 وMD5 وSHA-1 وSHA-256 في تمريرة بث واحدة.';

  @override
  String get toolsHasherDrop => 'اسحب لعبة ROM هنا أو انقر للاستعراض';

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
  String get toolsIdentifying => 'جارٍ التعرّف…';

  @override
  String get toolsIdentifyGame => 'التعرّف على اللعبة (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'يرسل SHA-1 للملف إلى hasheous.org. فعّله في الإعدادات → الميزات عبر الإنترنت.';

  @override
  String get toolsWatchStopped => 'تم إيقاف المراقبة.';

  @override
  String get toolsWatchNeedFolders => 'اختر مجلد الإدخال ومجلد الإخراج أولاً.';

  @override
  String get toolsChooseFolder => 'اختيار مجلد…';

  @override
  String get toolsWatchIntro => 'حوّل ألعاب ROM تلقائيًا عند وصولها إلى مجلد.';

  @override
  String get toolsInputFolder => 'مجلد الإدخال';

  @override
  String get toolsOutputFolder => 'مجلد الإخراج';

  @override
  String get toolsTargetFormat => 'التنسيق الهدف';

  @override
  String get toolsDeleteSource => 'حذف المصدر بعد التحويل';

  @override
  String get toolsStopWatching => 'إيقاف المراقبة';

  @override
  String get toolsStartWatching => 'بدء المراقبة';

  @override
  String get toolsActive => 'نشط';

  @override
  String get toolsLiveLog => 'سجل مباشر';

  @override
  String get toolsNoActivity => 'لا يوجد نشاط بعد.';

  @override
  String themeSaved(String name) {
    return 'تم حفظ السمة \"$name\"!';
  }

  @override
  String get toolsClearCompleted => 'مسح المكتمل';

  @override
  String get toolsOpenCue => 'فتح .cue';

  @override
  String get toolsSave => 'حفظ';

  @override
  String get toolsSelectMameDat => 'اختيار ملف MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'لم يتم اختيار DAT';

  @override
  String get toolsSelectArcadeRomsFolder => 'اختيار مجلد ROMs الأركيد';

  @override
  String get toolsNoFolderSelected => 'لم يتم اختيار مجلد';

  @override
  String get toolsAuditArcadeCollection => 'تدقيق مجموعة الأركيد';

  @override
  String get toolsArcadeIntro =>
      'يدقق مجموعات ROMs الأركيد مقابل MAME XML / Logiqx DAT: يفحص CRC للشرائح وتبعيات BIOS / المجموعة الأصلية وصور CHD.';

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
  String get toolsRomCollectionFolder => 'مجلد مجموعة ROMs';

  @override
  String get toolsDatLibrary => 'مكتبة DAT';

  @override
  String get toolsRomFolder => 'مجلد ROMs';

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
  String get toolsRegionPriorityOrder => 'ترتيب أولوية المناطق';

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
    return 'ستتم إعادة تسمية $count ملفات (تشغيل تجريبي)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return 'تمت إعادة تسمية $count ملفات بنجاح';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'فشل إعادة التسمية: $error';
  }

  @override
  String get toolsPreviewRename => 'معاينة إعادة التسمية';

  @override
  String get toolsRename => 'إعادة تسمية';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'النتائج: $matched متطابق · $unmatched غير متطابق';
  }

  @override
  String get toolsMissingChdDisks => 'أقراص CHD المفقودة';

  @override
  String get toolsRequiredChdImage => 'صورة CHD المطلوبة';

  @override
  String get settingsPerformance => 'الأداء';

  @override
  String get settingsSimdMode => 'وضع SIMD (CHD فائق السرعة)';

  @override
  String get settingsSimdModeSub =>
      'تسريع إنشاء واستخراج CHD باستخدام نسخة chdman المحسّنة بـ SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'حول وضع SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'يستخدم وضع SIMD نسخة chdman-simd منفصلة على x86_64. يضيف خط أنابيب ثلاثي التخزين المؤقت يقوم بفك ضغط كتل CHD التالية أثناء حساب تجزئة الكتلة الحالية، وتجزئة AVX2 وSHA-NI يتم توزيعها وقت التشغيل، وفك ضغط zlib-ng، وتحسين FLAC/LZMA. عادةً ما يصبح إنشاء CHD واستخراجه أسرع بنحو ~3x، بينما يبقى ملف .chd الناتج متطابقًا بايتًا ببايت. تستخدم وحدات المعالجة المركزية التي لا تدعم AVX2 أو SHA-NI مسارات SSE2 المحسّنة تلقائيًا. على ARM64، أو عندما لا يكون chdman-simd مثبتًا، يعود OpenROM تلقائيًا إلى برنامج chdman القياسي.';

  @override
  String get pluginRunAction => 'تشغيل';

  @override
  String get pluginRunning => 'جارٍ التشغيل...';

  @override
  String pluginRunSuccess(String name) {
    return 'اكتمل $name بنجاح';
  }

  @override
  String pluginRunFailed(String error) {
    return 'فشل إجراء الإضافة: $error';
  }

  @override
  String get pluginTrustVerified => 'ناشر موثّق';

  @override
  String get pluginTrustScript => 'إضافة برمجية — تشغّل تعليمات على جهازك';

  @override
  String get pluginTrustUnverified => 'ناشر غير موثّق';

  @override
  String get pluginUiTitle => 'إضافة';

  @override
  String get pluginUiDescription => 'املأ الحقول ثم شغّل إجراءً.';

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
  String get pluginUiNoUi => 'لا توفر هذه الإضافة واجهة.';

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
      'تشغّل هذه الإضافة برنامجًا خارج حماية OpenROM. شغّل فقط الإضافات التي تثق بها.';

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
  String get patcherNamingPatch => 'اسم ملف الرقعة';

  @override
  String get patcherArchiveRom => 'أرشيف — يتم ترقيع ROM في مكانه';

  @override
  String get patcherBatchBuild => 'إنشاء دفعي';

  @override
  String get patcherBatchHint => 'إنشاء رقعة واحدة لكل ROM معدّل';

  @override
  String get patcherBatchModified => 'ROM معدّلة';

  @override
  String get patcherBatchAddFiles => 'إضافة ملفات';

  @override
  String get patcherBatchEmpty => 'لم تتم إضافة أي ROM معدّلة بعد.';

  @override
  String get patcherBatchOutputDir => 'مجلد الإخراج';

  @override
  String get patcherBatchRun => 'إنشاء الرقعات';

  @override
  String get patcherBatchResults => 'نتائج الدفعة';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'تم الإنشاء: $built • فشل: $failed';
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
  String get presetTitle => 'إعداد المحاكي';

  @override
  String get presetNone => 'بلا';

  @override
  String get presetNoneDesc => 'استخدم الصيغة المحددة في الإعدادات.';

  @override
  String get presetAuto => 'تلقائي (الأفضل لكل جهاز)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'PS2 disc images -> CHD in DVD mode. One file per game, fast to browse in PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'PS1 disc images -> CHD in CD mode. Multi-disc games get an M3U playlist.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'PSP ISOs -> CSO with 2048-byte blocks for PPSSPP and PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'GameCube and Wii images -> RVZ (zstd:5). Smaller than ISO with fast loading.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Best format per console, copied into EmuDeck/ES-DE folders.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Best format per console, copied into RetroDECK folders.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Best format per console, copied into Batocera folders.';

  @override
  String get deleteSourceAfterConversion => 'حذف المصدر بعد التحويل';

  @override
  String get settingsDeleteSourceSub =>
      'Only after a successful integrity check.';

  @override
  String get settingsDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncTitle => 'مزامنة الأجهزة المحمولة';

  @override
  String get syncIntro =>
      'Convert and copy only the missing games to an SD card or handheld. Existing target files are skipped.';

  @override
  String get syncSourceFolder => 'مجلد المصدر';

  @override
  String get syncTargetFolder => 'مجلد الهدف (بطاقة SD)';

  @override
  String get syncFrontend => 'تخطيط المجلدات';

  @override
  String get syncPreset => 'إعداد';

  @override
  String get syncFrontendNone => 'Flat (no console folders)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'تفضيل إصدارات RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'When duplicate titles exist, keep the edition RA recognises.';

  @override
  String get syncVerifyAfter => 'التحقق بعد التحويل';

  @override
  String get syncVerifyAfterSub =>
      'Checks CHD/nintool output and CSO data before finishing.';

  @override
  String get syncDeleteSource => 'حذف المصدر بعد المزامنة';

  @override
  String get syncDeleteSourceSub => 'Only after a successful integrity check.';

  @override
  String get syncDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncEstimate => 'تقدير';

  @override
  String get syncStart => 'بدء المزامنة';

  @override
  String get syncChooseFolders => 'Choose a source folder and a target folder.';

  @override
  String get syncPlanTitle => 'خطة المزامنة';

  @override
  String syncPlanScanned(String count) {
    return 'Files scanned: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Required: $required - Free: $free';
  }

  @override
  String get syncNotEnoughSpace => 'لا توجد مساحة حرة كافية على الهدف.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Converted: $converted - Copied: $copied - Skipped: $skipped - Failed: $failed';
  }

  @override
  String get syncLastPlan => 'Last estimate';

  @override
  String get syncDeleteConfirmTitle => 'Delete source files?';

  @override
  String get syncDeleteConfirmBody =>
      'Source files are deleted only after each output passes verification. This cannot be undone.';

  @override
  String get syncDeleteConfirmAction => 'Delete sources';

  @override
  String get cancel => 'إلغاء';

  @override
  String get close => 'إغلاق';
}
