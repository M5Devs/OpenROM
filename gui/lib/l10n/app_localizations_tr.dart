// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Turkish (`tr`).
class AppLocalizationsTr extends AppLocalizations {
  AppLocalizationsTr([String locale = 'tr']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Evrensel ROM Dönüştürme Paketi';

  @override
  String get convertButton => 'Dönüştür';

  @override
  String convertButtonWithCount(int count) {
    return 'Dönüştür ($count dosya)';
  }

  @override
  String get dropZoneHint => 'ROM dosyalarını buraya sürükleyip bırakın';

  @override
  String get dropZoneSubHint => 'veya göz atmak için tıklayın';

  @override
  String get settingsTitle => 'Dönüştürme Ayarları';

  @override
  String get outputFormat => 'Çıktı Biçimi';

  @override
  String get compressionLevel => 'Sıkıştırma Düzeyi';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Yüksek';

  @override
  String get compressionMax => 'En Yüksek';

  @override
  String get postProcessing => 'Son İşlem';

  @override
  String get verifyAfterConversion => 'Dönüştürmeden sonra doğrula';

  @override
  String get outputDestination => 'Çıktı Konumu';

  @override
  String get browse => 'Göz At';

  @override
  String get statusWaiting => 'Bekliyor...';

  @override
  String get statusConverting => 'Dönüştürülüyor...';

  @override
  String get statusDone => 'Tamam';

  @override
  String get statusFailed => 'Başarısız';

  @override
  String get settingsScreen => 'Ayarlar';

  @override
  String get aboutScreen => 'Hakkında';

  @override
  String get themeScreen => 'Temalar';

  @override
  String get errorCoreNotFound => 'openrom-core uygulama klasöründe yok.';

  @override
  String get errorUnsupportedFormat =>
      'Bu biçim seçilen çıktı biçimine dönüştürülemez.';

  @override
  String get errorDiskSpace =>
      'Bu dönüştürmeyi tamamlamak için yeterli boş alan yok.';

  @override
  String get errorToolFailed =>
      'Dönüştürme aracı (chdman/maxcso) beklenmedik şekilde kapandı.';

  @override
  String get errorConversionFailed => 'Dönüştürme tamamlanmadan durdu.';

  @override
  String get errorFileNotFound => 'Girdi dosyası taşındı veya silindi.';

  @override
  String get errorOutputDirNotFound =>
      'Seçilen çıktı klasörü artık mevcut değil.';

  @override
  String get errorPermissionDenied => 'OpenROM çıktı klasörüne yazamıyor.';

  @override
  String get errorCorruptedFile => 'Dosya bozuk görünüyor veya 0 bayt.';

  @override
  String get errorUnknown => 'Bir şeyler ters gitti. Bu bir hata olabilir.';

  @override
  String get errorDetailsLabel => 'Ayrıntılar';

  @override
  String get errorSandboxPermissionTitle => 'Flatpak izni gerekli';

  @override
  String get errorSandboxPermission =>
      'OpenROM bu yolu Flatpak korumalı alanında okuyamıyor. Flatseal\'de bu klasöre erişim verin ve tekrar deneyin.';

  @override
  String get errorSandboxPermissionActionLabel => 'Flatseal\'i aç';

  @override
  String get retryButton => 'Yeniden dene';

  @override
  String get closeButton => 'Kapat';

  @override
  String get reportBugButton => 'Hata bildir';

  @override
  String get clearQueue => 'Kuyruğu temizle';

  @override
  String get removeFile => 'Kaldır';

  @override
  String get openOutputFolder => 'Çıktı klasörünü aç';

  @override
  String get patcherTitle => 'ROM Yamalayıcı';

  @override
  String get patcherRomFile => 'ROM Dosyası';

  @override
  String get patcherPatchFile => 'Yama Dosyası';

  @override
  String get patcherOutputFile => 'Çıktı Dosyası';

  @override
  String get patcherSameFolder => 'ROM ile aynı klasör';

  @override
  String get patcherIgnoreChecksum => 'Sağlama toplamı hatalarını yoksay';

  @override
  String get patcherApplyButton => 'Yamayı uygula';

  @override
  String get patcherSuccess => 'Yama başarıyla uygulandı!';

  @override
  String get patcherFormat => 'Biçim';

  @override
  String get patcherChecksumPassed => 'geçti';

  @override
  String get patcherChecksumSkipped => 'atlandı';

  @override
  String get patcherQueueTab => 'Yama Kuyruğu';

  @override
  String get patcherQueueAddPatch => 'Yama ekle';

  @override
  String get patcherQueueEmpty => 'Yamaları sırayla uygulamak için ekleyin.';

  @override
  String get patcherQueueApplyButton => 'Kuyruğu uygula';

  @override
  String patcherQueueSuccess(int count) {
    return '$count yama uygulandı';
  }

  @override
  String get patcherQueueRemove => 'Kaldır';

  @override
  String get patcherQueueMoveUp => 'Yukarı taşı';

  @override
  String get patcherQueueMoveDown => 'Aşağı taşı';

  @override
  String get patcherQueueOverwrite => 'Kaynak ROM\'un üzerine yaz';

  @override
  String get patcherDropHint => 'ROM ve yama dosyalarını buraya bırakın';

  @override
  String get toolsTitle => 'Araçlar';

  @override
  String get compressorTitle => 'ROM Sıkıştırıcı';

  @override
  String get compressorAddFiles => 'Dosya Ekle';

  @override
  String get compressorAddFolder => 'Klasör Ekle';

  @override
  String get compressorOutputFormat => 'Çıktı Biçimi';

  @override
  String get compressorLevel => 'Sıkıştırma Düzeyi';

  @override
  String get compressorLevelFast => 'Hızlı';

  @override
  String get compressorLevelNormal => 'Normal';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Bitince kaynağı sil';

  @override
  String get compressorSameFolder => 'Kaynakla aynı klasör';

  @override
  String compressorButton(int count) {
    return 'Sıkıştır ($count dosya)';
  }

  @override
  String get compressorSkipped => 'Atlandı (zaten sıkıştırılmış)';

  @override
  String get m3uTitle => 'M3U Oluşturucu';

  @override
  String get m3uDropHint => 'Disk dosyalarını buraya bırakın';

  @override
  String get m3uOutputLabel => 'Çıktı klasörü';

  @override
  String get m3uButton => 'M3U Oluştur';

  @override
  String m3uSuccess(String filename) {
    return 'Oluşturuldu: $filename';
  }

  @override
  String get cueGeneratorTitle => 'CUE Oluşturucu';

  @override
  String get cueGeneratorBinFile => 'BIN Dosyası';

  @override
  String get cueGeneratorDetectedMode => 'Algılanan mod';

  @override
  String get cueGeneratorButton => 'CUE Oluştur';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Oluşturuldu: $filename';
  }

  @override
  String get binMergerTitle => 'BIN Birleştirici';

  @override
  String get binMergerCueFile => 'CUE Dosyası (çok parçalı)';

  @override
  String binMergerDetected(int count) {
    return 'Algılandı: $count BIN dosyası';
  }

  @override
  String get binMergerButton => 'BIN\'leri birleştir';

  @override
  String binMergerSuccess(String filename) {
    return 'Birleştirildi: $filename';
  }

  @override
  String get headerRemoverTitle => 'Üst Bilgi Kaldırıcı';

  @override
  String get headerRemoverSystem => 'Sistem';

  @override
  String get headerRemoverFound => 'Üst bilgi bulundu';

  @override
  String get headerRemoverNotFound => 'Üst bilgi bulunamadı';

  @override
  String get headerRemoverConfidence => 'Güven';

  @override
  String get headerRemoverBackup => 'Yedek tut (.bak)';

  @override
  String get headerRemoverButton => 'Üst bilgiyi kaldır';

  @override
  String headerRemoverSuccess(String filename) {
    return 'Temiz ROM: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Kopyalayıcı üst bilgisi algılanmadı.';

  @override
  String get onlineFeaturesSection => 'Çevrimiçi Özellikler';

  @override
  String get onlineFeaturesSub =>
      'Tüm özellikler isteğe bağlıdır. Onayınız olmadan hiçbir veri toplanmaz.';

  @override
  String get autoUpdateTitle => 'Güncellemeleri otomatik denetle';

  @override
  String get autoUpdateSub =>
      'Başlangıçta GitHub\'da daha yeni bir sürüm olup olmadığını denetler';

  @override
  String get autoUpdateCheckNow => 'Şimdi denetle';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Güncelsiniz ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Güncelleme mevcut: v$version';
  }

  @override
  String get autoUpdateDownload => 'İndir';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'RetroAchievements hash denetimini etkinleştir';

  @override
  String get raEnabledSub =>
      'Yüklemeden önce ROM\'un desteklenip desteklenmediğini denetler';

  @override
  String get raUsername => 'Kullanıcı adı';

  @override
  String get raApiKey => 'API anahtarı';

  @override
  String get raApiKeyHint =>
      'Anahtarınızı retroachievements.org/settings adresinden alın';

  @override
  String get raHashChecking => 'Hash denetleniyor...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Destekleniyor — $title ($count başarım)';
  }

  @override
  String get raHashNotFound => '⚠️ RetroAchievements\'ta bulunamadı';

  @override
  String get raSaveCredentials => 'Kaydet';

  @override
  String get navPatch => 'Yama';

  @override
  String get navTools => 'Araçlar';

  @override
  String get navPlugins => 'Eklentiler';

  @override
  String get mediaTypeTitle => 'Tanınmayan Ortam Türü';

  @override
  String mediaTypeBody(String file) {
    return 'Tanınmayan ortam türü: Bu oyun CD mi yoksa DVD mi?\n\nDosya: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'İptal';

  @override
  String get commonOk => 'Tamam';

  @override
  String get commonAdd => 'Ekle';

  @override
  String get commonDone => 'Tamam';

  @override
  String get commonApply => 'Uygula';

  @override
  String get commonRemove => 'Kaldır';

  @override
  String get commonInstall => 'Yükle';

  @override
  String get pluginsTabInstalled => 'Yüklü Eklentiler 📦';

  @override
  String get pluginsTabStore => 'Eklenti Mağazası 🌐🛒';

  @override
  String get pluginsTabStudio => 'Oluştur / Stüdyo 🛠️';

  @override
  String get pluginsDropTitle => '.orplug arşivini buraya bırakın';

  @override
  String get pluginsDropSubtitle =>
      'Özel ROM araçları, uzantılar ve biçimler yükleyin';

  @override
  String get pluginsBrowse => '.orplug dosyasına göz at';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Yüklü Eklentiler ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Henüz eklenti yüklenmedi';

  @override
  String get pluginsEmptyBody =>
      'Yukarıya bir .orplug paketi bırakın veya mağazadaki topluluk eklentilerine göz atın.';

  @override
  String get pluginsUninstall => 'Kaldır';

  @override
  String get pluginsUninstallTitle => 'Eklentiyi kaldır';

  @override
  String pluginsUninstallBody(String name, String id) {
    return '\"$name\" ($id) eklentisini kaldırmak istediğinizden emin misiniz?';
  }

  @override
  String get pluginsInstallFailed => 'Yükleme başarısız';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name zaten yüklü';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name yüklendi';
  }

  @override
  String get storeTitle => 'Eklenti Pazaryeri';

  @override
  String get storeRefresh => 'Kataloğu yenile';

  @override
  String get storeSubtitleLive =>
      'Resmî ve topluluk eklentileri, doğrudan mağazadan sunulur.';

  @override
  String get storeSubtitleCached =>
      'Son önbelleğe alınmış katalog gösteriliyor. Yenilemek için yeniden bağlanın.';

  @override
  String get storeBadgeLive => 'Canlı';

  @override
  String get storeBadgeOffline => 'Çevrimdışı';

  @override
  String get storeSearchHint => 'Eklenti, yayıncı, rota ara…';

  @override
  String get storeAll => 'Tümü';

  @override
  String get storeOfflineTitle => 'ROMéo çevrimdışı';

  @override
  String get storeEmptyTitle => 'Henüz eklenti yayınlanmadı';

  @override
  String get storeNoMatchTitle => 'Filtrelerle eşleşen eklenti yok';

  @override
  String get storeOfflineBody =>
      'Mağazaya ulaşılamadı ve önbellek kopyası yok. Bağlantınızı denetleyip yenileyin.';

  @override
  String get storeEmptyBody =>
      'Yakında tekrar bakın — sık sık yeni eklentiler geliyor.';

  @override
  String get storeNoMatchBody =>
      'Farklı bir arama terimi veya kategori deneyin.';

  @override
  String get storeVerifiedPublisher => 'Doğrulanmış yayıncı';

  @override
  String get storeInstalled => 'Yüklü';

  @override
  String storeByPublisher(String name) {
    return '$name tarafından';
  }

  @override
  String storeCoreMin(String version) {
    return 'çekirdek ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Eklenti bağlantıdan yüklensin mi?';

  @override
  String get deepLinkBody =>
      'Bir openrom:// bağlantısı eklenti yüklemek istiyor. Devam etmeden önce inceleyin.';

  @override
  String get deepLinkPlugin => 'Eklenti';

  @override
  String get deepLinkId => 'Kimlik';

  @override
  String get deepLinkVersion => 'Sürüm';

  @override
  String get deepLinkPublisher => 'Yayıncı';

  @override
  String get deepLinkCategory => 'Kategori';

  @override
  String get deepLinkRequiresCore => 'Gerekli çekirdek';

  @override
  String get deepLinkVerified =>
      'İndirme, yüklemeden önce yayınlanan SHA-256 ile doğrulanır.';

  @override
  String get deepLinkNotFoundTitle => 'Eklenti bulunamadı';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Mağaza kataloğunda \"$id\" kimlikli eklenti bulunamadı.';
  }

  @override
  String get studioTitle => 'Görsel .orplug Oluşturucu Stüdyosu';

  @override
  String get studioIntro =>
      'Yeni bir eklenti başlatın veya var olan bir proje klasörünü açın.';

  @override
  String get studioNew => 'Yeni';

  @override
  String get studioOpen => 'Aç';

  @override
  String get studioRescan => 'Projeyi yeniden tara';

  @override
  String get studioIdentity => 'Kimlik Bilgileri';

  @override
  String get studioPluginId => 'Eklenti Kimliği';

  @override
  String get studioDisplayName => 'Görünen Ad';

  @override
  String get studioVersion => 'Sürüm (SemVer)';

  @override
  String get studioMinCore => 'En Düşük Çekirdek Sürümü';

  @override
  String get studioCategory => 'Kategori';

  @override
  String get studioPublisher => 'Yayıncı';

  @override
  String get studioPublisherId => 'Yayıncı Kimliği';

  @override
  String get studioPublisherName => 'Yayıncı Adı';

  @override
  String get studioVerified => 'Doğrulanmış';

  @override
  String get studioVerifiedTip =>
      'Doğrulanmış yayıncılar mağazada mavi onay alır';

  @override
  String get studioDescriptionRoutes => 'Açıklama ve Rotalar';

  @override
  String get studioDescription => 'Açıklama';

  @override
  String get studioRouteHint => 'Rota ekle (ör. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Henüz rota yok.';

  @override
  String get studioBinaries => 'İkili Dosyalar';

  @override
  String get studioBinariesHelp =>
      'Platform başına bir çalıştırılabilir dosya ekleyin. SHA-256 hash\'leri kaydederken veya derlerken otomatik hesaplanır.';

  @override
  String get studioNotSet => 'ayarlanmadı';

  @override
  String get studioReplace => 'Değiştir';

  @override
  String get studioExecutionArgs => 'Çalıştırma Bağımsız Değişkenleri';

  @override
  String get studioPlaceholders =>
      'Yer tutucular: bin (çalıştırılabilir) · in (girdi) · out (çıktı) · outdir (çıktı klasörü) · cue (CUE sayfası)';

  @override
  String get studioArgsTemplate => 'Bağımsız değişken şablonu';

  @override
  String get studioBuild => 'Derle';

  @override
  String get studioSaveManifest => 'Bildirimi kaydet';

  @override
  String get studioValidate => 'Doğrula';

  @override
  String get studioBuildPackage => '.orplug derle';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Son derleme: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Pazaryeri JSON\'unu kopyala';

  @override
  String get studioMarketplaceCopied => 'Pazaryeri JSON\'u kopyalandı';

  @override
  String get studioManifestValid => 'Bildirim geçerli';

  @override
  String get studioValidationIssues => 'Doğrulama sorunları';

  @override
  String get studioBuiltTitle => '.orplug derlendi';

  @override
  String get studioArchive => 'Arşiv';

  @override
  String get studioSize => 'Boyut';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes bayt';
  }

  @override
  String get studioMarketplaceEntry =>
      'Pazaryeri girdisi (mağaza kataloğuna yapıştırın):';

  @override
  String get studioCopyJson => 'JSON\'u kopyala';

  @override
  String get studioNewProjectTitle => 'Eklentinin oluşturulacağı yeri seçin';

  @override
  String get studioOpenProjectTitle => 'Eklenti proje klasörünü seçin';

  @override
  String get studioDefaultName => 'Aracım';

  @override
  String get themeEditorTitle => 'Tema Düzenleyici';

  @override
  String get themeThemeName => 'Tema Adı';

  @override
  String get themePickWallpaper =>
      'Duvar kağıdı seçin (GIF, PNG, JPG veya WebP)';

  @override
  String get themePickDropzone => 'Bırakma alanı görseli seçin (GIF veya PNG)';

  @override
  String get themePickFont => 'Arayüz yazı tipi seçin (TTF veya OTF)';

  @override
  String get themeImportSkinBundle => '.orskin paketini içe aktar';

  @override
  String get themeExportSkinBundle => '.orskin paketini dışa aktar';

  @override
  String get themeImportShort => '.orskin içe aktar';

  @override
  String get themeExportShort => '.orskin dışa aktar';

  @override
  String themeImportFailed(String error) {
    return 'İçe aktarma başarısız: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Dışa aktarma başarısız: $error';
  }

  @override
  String themeImported(String name) {
    return '\"$name\" teması içe aktarıldı';
  }

  @override
  String themeExported(String path) {
    return '$path konumuna dışa aktarıldı';
  }

  @override
  String get themePickColor => 'Renk seç';

  @override
  String get themeHue => 'Ton';

  @override
  String get themeSaturation => 'Doygunluk';

  @override
  String get themeValue => 'Parlaklık';

  @override
  String get themeColors => 'Renkler';

  @override
  String get themeBackground => 'Arka plan';

  @override
  String get themeSurface => 'Yüzey';

  @override
  String get themeAccent => 'Vurgu';

  @override
  String get themeTextPrimary => 'Birincil metin';

  @override
  String get themeTextSecondary => 'İkincil metin';

  @override
  String get themeSidebarBg => 'Kenar çubuğu arka planı';

  @override
  String get themeCardBg => 'Kart arka planı';

  @override
  String get themeTerminalBg => 'Terminal arka planı';

  @override
  String get themeTerminalText => 'Terminal metni';

  @override
  String get themeGeometry => 'Tema geometrisi ve duvar kağıdı';

  @override
  String get themeCornerRadius => 'Köşe yarıçapı';

  @override
  String get themeWallpaperOpacity => 'Duvar kağıdı opaklığı';

  @override
  String get themeWallpaperBlur => 'Duvar kağıdı bulanıklığı';

  @override
  String get themeChooseWallpaper => 'Duvar kağıdı seç';

  @override
  String get themeChooseDropzone => 'Bırakma alanını seç';

  @override
  String get themeChooseFont => 'Yazı tipi seç';

  @override
  String get themeSidebarTabs => 'Kenar çubuğu sekmeleri';

  @override
  String get themeSidebarTabsHelp =>
      'Bir sekmeyi kenar çubuğundan ve gezinmeden gizlemek için işaretini kaldırın.';

  @override
  String get themeSaveTheme => 'Temayı kaydet';

  @override
  String get themeLivePreview => 'Canlı önizleme';

  @override
  String get settingsLanguage => 'Dil';

  @override
  String get settingsAudioCodec => 'CD ses codec\'i (CHD)';

  @override
  String get settingsCodecFlac => 'Kayıpsız (FLAC) - önerilir';

  @override
  String get settingsCodecVorbis => 'En yüksek sıkıştırma (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Yeni oluşturulan CHD dosyalarında chdman verify çalıştırır';

  @override
  String get settingsSameFolder => 'Kaynak dosyayla aynı klasör';

  @override
  String get settingsSelectDir => 'Klasör seç...';

  @override
  String get settingsThemeSystem => 'Sistem';

  @override
  String get settingsThemeLight => 'Açık';

  @override
  String get settingsThemeDark => 'Koyu';

  @override
  String get settingsUpdateError => 'Güncellemeler denetlenirken hata';

  @override
  String get settingsRaSaved => 'RetroAchievements kimlik bilgileri kaydedildi';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Hasheous hash aramasını etkinleştir';

  @override
  String get settingsHasheousSub =>
      'ROM\'un SHA-1\'ini hasheous.org\'a göndererek oyunları tanımlar. Varsayılan olarak kapalıdır; yalnızca dosya hash\'i gönderilir.';

  @override
  String get batchTitle => 'Toplu işlem tamamlandı! 🎉';

  @override
  String batchSaved(String amount) {
    return '$amount tasarruf ettiniz';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'oyun',
      one: 'oyun',
    );
    return '($percent azalma) $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'dosya',
      one: 'dosya',
    );
    return '$count $_temp0 başarıyla işlendi!';
  }

  @override
  String get batchAwesome => 'Harika!';

  @override
  String get hasheousUnknown => 'Bilinmeyen başlık';

  @override
  String hasheousMore(int count) {
    return '+ $count tane daha';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return '$source içinde doğrulandı';
  }

  @override
  String get hasheousNoMatch => 'Koruma veritabanlarında eşleşme bulunamadı.';

  @override
  String get toolsTabCue => 'CUE Düzenleyici';

  @override
  String get toolsTabRenamer => 'ROM Yeniden Adlandırıcı';

  @override
  String get toolsTab1g1r => '1G1R Temizleyici';

  @override
  String get toolsTabHasher => 'ROM Hash Aracı';

  @override
  String get toolsWatchTitle => 'Klasör İzleme';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'CRC32, MD5, SHA-1 ve SHA-256\'yı tek bir akış geçişinde hesaplar.';

  @override
  String get toolsHasherDrop =>
      'Bir ROM\'u buraya sürükleyin veya göz atmak için tıklayın';

  @override
  String get toolsChooseFile => 'Dosya Seç';

  @override
  String get toolsComputeHashes => 'Hash\'leri hesapla';

  @override
  String get toolsResults => 'Sonuçlar';

  @override
  String get toolsCopyAll => 'Tümünü kopyala';

  @override
  String get toolsFileSize => 'Dosya Boyutu';

  @override
  String get toolsIdentifying => 'Tanımlanıyor…';

  @override
  String get toolsIdentifyGame => 'Oyunu tanımla (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Dosyanın SHA-1\'ini hasheous.org\'a gönderir. Ayarlar → Çevrimiçi Özellikler\'den etkinleştirin.';

  @override
  String get toolsWatchStopped => 'İzleme durduruldu.';

  @override
  String get toolsWatchNeedFolders =>
      'Önce bir girdi ve bir çıktı klasörü seçin.';

  @override
  String get toolsChooseFolder => 'Klasör seç…';

  @override
  String get toolsWatchIntro =>
      'ROM\'ları klasöre geldiklerinde otomatik olarak dönüştürün.';

  @override
  String get toolsInputFolder => 'Girdi Klasörü';

  @override
  String get toolsOutputFolder => 'Çıktı Klasörü';

  @override
  String get toolsTargetFormat => 'Hedef Biçim';

  @override
  String get toolsDeleteSource => 'Dönüştürmeden sonra kaynağı sil';

  @override
  String get toolsStopWatching => 'İzlemeyi durdur';

  @override
  String get toolsStartWatching => 'İzlemeyi başlat';

  @override
  String get toolsActive => 'Etkin';

  @override
  String get toolsLiveLog => 'Canlı Günlük';

  @override
  String get toolsNoActivity => 'Henüz etkinlik yok.';

  @override
  String themeSaved(String name) {
    return '\"$name\" teması kaydedildi!';
  }

  @override
  String get toolsClearCompleted => 'Tamamlananları temizle';

  @override
  String get toolsOpenCue => '.cue aç';

  @override
  String get toolsSave => 'Kaydet';

  @override
  String get toolsSelectMameDat => 'MAME XML / DAT dosyası seç';

  @override
  String get toolsNoDatSelected => 'DAT seçilmedi';

  @override
  String get toolsSelectArcadeRomsFolder => 'Arcade ROM klasörünü seç';

  @override
  String get toolsNoFolderSelected => 'Klasör seçilmedi';

  @override
  String get toolsAuditArcadeCollection => 'Arcade koleksiyonunu denetle';

  @override
  String get toolsArcadeIntro =>
      'Arcade ROM setlerini MAME XML / Logiqx DAT ile karşılaştırır — çip CRC\'lerini, BIOS / üst bağımlılıklarını ve CHD görüntülerini denetler.';

  @override
  String get toolsArcadeManagerTitle => 'Arcade / MAME Yöneticisi';

  @override
  String get toolsAuditingCollection => 'Koleksiyon denetleniyor…';

  @override
  String toolsAuditFailed(String error) {
    return 'Denetim başarısız: $error';
  }

  @override
  String get toolsSelectFolder => 'Klasör Seç';

  @override
  String get toolsImportDat => 'DAT içe aktar';

  @override
  String get toolsRomCollectionFolder => 'ROM Koleksiyonu Klasörü';

  @override
  String get toolsDatLibrary => 'DAT Kitaplığı';

  @override
  String get toolsRomFolder => 'ROM Klasörü';

  @override
  String get toolsScan => 'Tara';

  @override
  String get toolsDryRun => 'Deneme çalıştırması';

  @override
  String get toolsDryRunPreview => 'Deneme Çalıştırması / Önizleme';

  @override
  String get toolsNoDatsImported =>
      'Henüz DAT içe aktarılmadı. No-Intro veya Redump DAT dosyası içe aktarın.';

  @override
  String get toolsRegionPriorityOrder => 'Bölge Önceliği Sırası';

  @override
  String get toolsDatImported => 'DAT başarıyla içe aktarıldı';

  @override
  String toolsImportFailed(String error) {
    return 'İçe aktarma başarısız: $error';
  }

  @override
  String get toolsScanning => 'Taranıyor...';

  @override
  String toolsScanFailed(String error) {
    return 'Tarama başarısız: $error';
  }

  @override
  String get toolsSimulating => 'Benzetim yapılıyor...';

  @override
  String get toolsRenaming => 'Yeniden adlandırılıyor...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count dosya yeniden adlandırılacak (deneme çalıştırması)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count dosya başarıyla yeniden adlandırıldı';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Yeniden adlandırma başarısız: $error';
  }

  @override
  String get toolsPreviewRename => 'Yeniden adlandırmayı önizle';

  @override
  String get toolsRename => 'Yeniden adlandır';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Sonuçlar: $matched eşleşti · $unmatched eşleşmedi';
  }

  @override
  String get toolsMissingChdDisks => 'Eksik CHD Diskleri';

  @override
  String get toolsRequiredChdImage => 'gerekli CHD görüntüsü';

  @override
  String get settingsPerformance => 'Performans';

  @override
  String get settingsSimdMode => 'SIMD Modu (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'SIMD ile optimize edilmiş chdman derlemesiyle CHD oluşturma ve çıkarmayı hızlandırın.';

  @override
  String get settingsSimdModeInfoTooltip => 'SIMD Modu Hakkında';

  @override
  String get settingsSimdModeInfoBody =>
      'SIMD Modu, x86_64 üzerinde ayrı bir chdman-simd derlemesi kullanır. Geçerli blok hash\'lenirken sonraki CHD bloklarını açan üçlü tampon ardışık düzeni, çalışma zamanında dağıtılan AVX2 ve SHA-NI hash\'leme, zlib-ng inflate ve FLAC/LZMA ayarı ekler. CHD oluşturma ve çıkarma genellikle ~3x\'e kadar daha hızlıdır, .chd çıktısı ise bayt bayt aynı kalır. AVX2 veya SHA-NI olmayan CPU\'lar otomatik olarak optimize edilmiş SSE2 yollarını kullanır. ARM64\'te veya chdman-simd yüklü değilse OpenROM otomatik olarak standart chdman\'a döner.';

  @override
  String get pluginRunAction => 'Çalıştır';

  @override
  String get pluginRunning => 'Çalışıyor...';

  @override
  String pluginRunSuccess(String name) {
    return '$name başarıyla tamamlandı';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Eklenti eylemi başarısız: $error';
  }

  @override
  String get pluginTrustVerified => 'Doğrulanmış yayıncı';

  @override
  String get pluginTrustScript => 'Betik eklentisi — bu cihazda kod çalıştırır';

  @override
  String get pluginTrustUnverified => 'Doğrulanmamış yayıncı';

  @override
  String get pluginUiTitle => 'Eklenti';

  @override
  String get pluginUiDescription =>
      'Alanları doldurun ve bir eylem çalıştırın.';

  @override
  String get pluginUiSelectFile => 'Dosya Seç';

  @override
  String get pluginUiSelectFiles => 'Dosya Seç';

  @override
  String get pluginUiSaveFile => 'Çıktı dosyası seç';

  @override
  String get pluginUiSelectFolder => 'Klasör Seç';

  @override
  String get pluginUiOutputDir => 'Çıktı Klasörü';

  @override
  String get pluginUiChooseOption => 'Bir seçenek seçin';

  @override
  String get pluginUiRequired => 'Zorunlu';

  @override
  String get pluginUiRun => 'Eylemi çalıştır';

  @override
  String get pluginUiNoUi => 'Bu eklenti arayüz sunmaz.';

  @override
  String get pluginUiRequiredFields => 'Önce zorunlu alanları doldurun.';

  @override
  String get pluginUiLog => 'Çıktı';

  @override
  String pluginUiExitCode(int code) {
    return 'Çıkış kodu: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Bu eklenti OpenROM korumalı alanı dışında betik çalıştırır. Yalnızca güvendiğiniz eklentileri çalıştırın.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Desteklenmeyen arayüz öğesi: $type';
  }

  @override
  String get patcherOutputNaming => 'Çıktı adı';

  @override
  String get patcherNamingSuffix => 'Sonek (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Yama dosyası adı';

  @override
  String get patcherArchiveRom => 'Arşivle — ROM yerinde yamalanır';

  @override
  String get patcherBatchBuild => 'Toplu Derleme';

  @override
  String get patcherBatchHint => 'Değiştirilen her ROM için bir yama oluştur';

  @override
  String get patcherBatchModified => 'Değiştirilen ROM\'lar';

  @override
  String get patcherBatchAddFiles => 'Dosya Ekle';

  @override
  String get patcherBatchEmpty => 'Henüz değiştirilmiş ROM eklenmedi.';

  @override
  String get patcherBatchOutputDir => 'Çıktı Klasörü';

  @override
  String get patcherBatchRun => 'Yamaları derle';

  @override
  String get patcherBatchResults => 'Toplu iş sonuçları';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Derlendi: $built • Başarısız: $failed';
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
  String get presetTitle => 'Emülatör ön ayarı';

  @override
  String get presetNone => 'Yok';

  @override
  String get presetNoneDesc => 'Ayarlar\'da seçilen biçimi kullanır.';

  @override
  String get presetAuto => 'Otomatik (konsol başına en iyi)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'PS2 disk görüntüleri -> DVD modunda CHD. Oyun başına bir dosya, PCSX2\'de hızlı gezinme.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'PS1 disk görüntüleri -> CD modunda CHD. Çok diskli oyunlara M3U oynatma listesi eklenir.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'PSP ISO\'ları -> PPSSPP ve PS Vita Adrenaline için 2048 baytlık bloklarla CSO.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'GameCube ve Wii görüntüleri -> RVZ (zstd:5). ISO\'dan küçük ve hızlı yükleme.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Konsol başına en iyi biçim, EmuDeck/ES-DE klasörlerine kopyalanır.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Konsol başına en iyi biçim, RetroDECK klasörlerine kopyalanır.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Konsol başına en iyi biçim, Batocera klasörlerine kopyalanır.';

  @override
  String get deleteSourceAfterConversion => 'Dönüştürmeden sonra kaynağı sil';

  @override
  String get settingsDeleteSourceSub =>
      'Yalnızca bütünlük denetimi başarılı olduktan sonra.';

  @override
  String get settingsDeleteSourceWarning =>
      'Uyarı: kaynak dosyalar kalıcı olarak silinir. Yedeklerinizi saklayın.';

  @override
  String get syncTitle => 'Taşınabilir Cihaz Eşitleme';

  @override
  String get syncIntro =>
      'Yalnızca eksik oyunları bir SD karta veya taşınabilir cihaza dönüştürüp kopyalayın. Var olan hedef dosyalar atlanır.';

  @override
  String get syncSourceFolder => 'Kaynak klasör';

  @override
  String get syncTargetFolder => 'Hedef klasör (SD kart)';

  @override
  String get syncFrontend => 'Klasör düzeni';

  @override
  String get syncPreset => 'Ön ayar';

  @override
  String get syncFrontendNone => 'Düz (konsol klasörü yok)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'RetroAchievements sürümlerini tercih et';

  @override
  String get syncRaPreferredSub =>
      'Yinelenen başlıklarda RA\'nın tanıdığı sürümü koru.';

  @override
  String get syncVerifyAfter => 'Dönüştürmeden sonra doğrula';

  @override
  String get syncVerifyAfterSub =>
      'Bitirmeden önce CHD/nintool çıktısını ve CSO verilerini denetler.';

  @override
  String get syncDeleteSource => 'Eşitlemeden sonra kaynağı sil';

  @override
  String get syncDeleteSourceSub =>
      'Yalnızca bütünlük denetimi başarılı olduktan sonra.';

  @override
  String get syncDeleteSourceWarning =>
      'Uyarı: kaynak dosyalar kalıcı olarak silinir. Yedeklerinizi saklayın.';

  @override
  String get syncEstimate => 'Tahmin et';

  @override
  String get syncStart => 'Eşitlemeyi başlat';

  @override
  String get syncChooseFolders => 'Bir kaynak ve bir hedef klasör seçin.';

  @override
  String get syncPlanTitle => 'Eşitleme planı';

  @override
  String syncPlanScanned(String count) {
    return 'Taranan dosyalar: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Gerekli: $required - Boş: $free';
  }

  @override
  String get syncNotEnoughSpace => 'Hedefte yeterli boş alan yok.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Dönüştürülen: $converted - Kopyalanan: $copied - Atlanan: $skipped - Başarısız: $failed';
  }

  @override
  String get syncLastPlan => 'Son tahmin';

  @override
  String get syncDeleteConfirmTitle => 'Kaynak dosyalar silinsin mi?';

  @override
  String get syncDeleteConfirmBody =>
      'Kaynak dosyalar yalnızca her çıktı doğrulamayı geçtikten sonra silinir. Bu işlem geri alınamaz.';

  @override
  String get syncDeleteConfirmAction => 'Kaynakları sil';

  @override
  String get cancel => 'İptal';

  @override
  String get close => 'Kapat';
}
