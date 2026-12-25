// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Japanese (`ja`).
class AppLocalizationsJa extends AppLocalizations {
  AppLocalizationsJa([String locale = 'ja']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'ROM変換スイート';

  @override
  String get convertButton => '変換';

  @override
  String convertButtonWithCount(int count) {
    return '変換 ($count ファイル)';
  }

  @override
  String get dropZoneHint => 'ROMファイルをここにドラッグ＆ドロップ';

  @override
  String get dropZoneSubHint => 'またはクリックして参照';

  @override
  String get settingsTitle => '変換設定';

  @override
  String get outputFormat => '出力形式';

  @override
  String get compressionLevel => '圧縮レベル';

  @override
  String get compressionNormal => '標準';

  @override
  String get compressionHigh => '高';

  @override
  String get compressionMax => '最大';

  @override
  String get postProcessing => '後処理';

  @override
  String get verifyAfterConversion => '変換後に検証';

  @override
  String get outputDestination => '出力先';

  @override
  String get browse => '参照';

  @override
  String get statusWaiting => '待機中...';

  @override
  String get statusConverting => '変換中...';

  @override
  String get statusDone => '完了';

  @override
  String get statusFailed => '失敗';

  @override
  String get settingsScreen => '設定';

  @override
  String get aboutScreen => 'このアプリについて';

  @override
  String get themeScreen => 'テーマ';

  @override
  String get errorCoreNotFound => 'openrom-core がアプリフォルダにありません。';

  @override
  String get errorUnsupportedFormat => 'この形式は選択した出力形式に変換できません。';

  @override
  String get errorDiskSpace => 'この変換を完了するための空き容量が不足しています。';

  @override
  String get errorToolFailed => '変換ツール（chdman/maxcso）が予期せず終了しました。';

  @override
  String get errorConversionFailed => '変換は完了前に停止しました。';

  @override
  String get errorFileNotFound => '入力ファイルが移動または削除されました。';

  @override
  String get errorOutputDirNotFound => '選択した出力フォルダは存在しません。';

  @override
  String get errorPermissionDenied => 'OpenROM は出力フォルダに書き込めません。';

  @override
  String get errorCorruptedFile => 'ファイルが破損しているか、0 バイトです。';

  @override
  String get errorUnknown => '問題が発生しました。バグの可能性があります。';

  @override
  String get errorDetailsLabel => '詳細';

  @override
  String get errorSandboxPermissionTitle => 'Flatpak の権限が必要です';

  @override
  String get errorSandboxPermission =>
      'OpenROM は Flatpak サンドボックス内でこのパスを読み取れません。Flatseal でこのフォルダへのアクセスを許可してから再試行してください。';

  @override
  String get errorSandboxPermissionActionLabel => 'Flatseal を開く';

  @override
  String get retryButton => '再試行';

  @override
  String get closeButton => '閉じる';

  @override
  String get reportBugButton => 'バグを報告';

  @override
  String get clearQueue => 'キューをクリア';

  @override
  String get removeFile => '削除';

  @override
  String get openOutputFolder => '出力フォルダを開く';

  @override
  String get patcherTitle => 'ROM パッチャー';

  @override
  String get patcherRomFile => 'ROM ファイル';

  @override
  String get patcherPatchFile => 'パッチファイル';

  @override
  String get patcherOutputFile => '出力ファイル';

  @override
  String get patcherSameFolder => 'ROM と同じフォルダ';

  @override
  String get patcherIgnoreChecksum => 'チェックサムエラーを無視';

  @override
  String get patcherApplyButton => 'パッチを適用';

  @override
  String get patcherSuccess => 'パッチを適用しました！';

  @override
  String get patcherFormat => '形式';

  @override
  String get patcherChecksumPassed => '合格';

  @override
  String get patcherChecksumSkipped => 'スキップ';

  @override
  String get patcherQueueTab => 'パッチキュー';

  @override
  String get patcherQueueAddPatch => 'パッチを追加';

  @override
  String get patcherQueueEmpty => 'パッチを追加すると順番に適用されます。';

  @override
  String get patcherQueueApplyButton => 'キューを適用';

  @override
  String patcherQueueSuccess(int count) {
    return '$count 個のパッチを適用しました';
  }

  @override
  String get patcherQueueRemove => '削除';

  @override
  String get patcherQueueMoveUp => '上へ移動';

  @override
  String get patcherQueueMoveDown => '下へ移動';

  @override
  String get patcherQueueOverwrite => '元の ROM を上書き';

  @override
  String get patcherDropHint => 'ROM とパッチのファイルをここにドロップ';

  @override
  String get toolsTitle => 'ツール';

  @override
  String get compressorTitle => 'ROM コンプレッサー';

  @override
  String get compressorAddFiles => 'ファイルを追加';

  @override
  String get compressorAddFolder => 'フォルダを追加';

  @override
  String get compressorOutputFormat => '出力形式';

  @override
  String get compressorLevel => '圧縮レベル';

  @override
  String get compressorLevelFast => '高速';

  @override
  String get compressorLevelNormal => '標準';

  @override
  String get compressorLevelUltra => '最大';

  @override
  String get compressorDeleteSource => '完了後に元ファイルを削除';

  @override
  String get compressorSameFolder => '元ファイルと同じフォルダ';

  @override
  String compressorButton(int count) {
    return '圧縮 ($count ファイル)';
  }

  @override
  String get compressorSkipped => 'スキップ（圧縮済み）';

  @override
  String get m3uTitle => 'M3U ジェネレーター';

  @override
  String get m3uDropHint => 'ディスクファイルをここにドロップ';

  @override
  String get m3uOutputLabel => '出力フォルダ';

  @override
  String get m3uButton => 'M3U を生成';

  @override
  String m3uSuccess(String filename) {
    return '作成: $filename';
  }

  @override
  String get cueGeneratorTitle => 'CUE ジェネレーター';

  @override
  String get cueGeneratorBinFile => 'BIN ファイル';

  @override
  String get cueGeneratorDetectedMode => '検出モード';

  @override
  String get cueGeneratorButton => 'CUE を生成';

  @override
  String cueGeneratorSuccess(String filename) {
    return '作成: $filename';
  }

  @override
  String get binMergerTitle => 'BIN 結合';

  @override
  String get binMergerCueFile => 'CUE ファイル（マルチトラック）';

  @override
  String binMergerDetected(int count) {
    return '検出: $count 個の BIN ファイル';
  }

  @override
  String get binMergerButton => 'BIN を結合';

  @override
  String binMergerSuccess(String filename) {
    return '結合: $filename';
  }

  @override
  String get headerRemoverTitle => 'ヘッダー除去';

  @override
  String get headerRemoverSystem => 'システム';

  @override
  String get headerRemoverFound => 'ヘッダーを検出';

  @override
  String get headerRemoverNotFound => 'ヘッダーなし';

  @override
  String get headerRemoverConfidence => '信頼度';

  @override
  String get headerRemoverBackup => 'バックアップを保持 (.bak)';

  @override
  String get headerRemoverButton => 'ヘッダーを除去';

  @override
  String headerRemoverSuccess(String filename) {
    return 'クリーンな ROM: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'コピアヘッダーは検出されませんでした。';

  @override
  String get onlineFeaturesSection => 'オンライン機能';

  @override
  String get onlineFeaturesSub => 'すべての機能は任意です。同意なしにデータは収集されません。';

  @override
  String get autoUpdateTitle => '更新を自動的に確認';

  @override
  String get autoUpdateSub => '起動時に GitHub で新しいバージョンを確認します';

  @override
  String get autoUpdateCheckNow => '今すぐ確認';

  @override
  String autoUpdateUpToDate(String version) {
    return '最新です ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return '更新があります: v$version';
  }

  @override
  String get autoUpdateDownload => 'ダウンロード';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'RetroAchievements のハッシュチェックを有効にする';

  @override
  String get raEnabledSub => '読み込む前に ROM が対応しているか確認します';

  @override
  String get raUsername => 'ユーザー名';

  @override
  String get raApiKey => 'API キー';

  @override
  String get raApiKeyHint => 'キーは retroachievements.org/settings で取得できます';

  @override
  String get raHashChecking => 'ハッシュを確認中...';

  @override
  String raHashFound(String title, int count) {
    return '✅ 対応 — $title（$count 個の実績）';
  }

  @override
  String get raHashNotFound => '⚠️ RetroAchievements で見つかりません';

  @override
  String get raSaveCredentials => '保存';

  @override
  String get navPatch => 'パッチ';

  @override
  String get navTools => 'ツール';

  @override
  String get navPlugins => 'プラグイン';

  @override
  String get mediaTypeTitle => '不明なメディア種別';

  @override
  String mediaTypeBody(String file) {
    return '不明なメディア種別: このゲームは CD ですか、DVD ですか？\n\nファイル: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'キャンセル';

  @override
  String get commonOk => 'OK';

  @override
  String get commonAdd => '追加';

  @override
  String get commonDone => '完了';

  @override
  String get commonApply => '適用';

  @override
  String get commonRemove => '削除';

  @override
  String get commonInstall => 'インストール';

  @override
  String get pluginsTabInstalled => 'インストール済みプラグイン 📦';

  @override
  String get pluginsTabStore => 'プラグインストア 🌐🛒';

  @override
  String get pluginsTabStudio => '作成 / スタジオ 🛠️';

  @override
  String get pluginsDropTitle => '.orplug アーカイブをここにドロップ';

  @override
  String get pluginsDropSubtitle => 'ROM ツール、拡張機能、独自形式をインストール';

  @override
  String get pluginsBrowse => '.orplug ファイルを参照';

  @override
  String pluginsInstalledHeading(int count) {
    return 'インストール済みプラグイン ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'プラグインはまだありません';

  @override
  String get pluginsEmptyBody =>
      '上に .orplug パッケージをドロップするか、ストアでコミュニティプラグインを探してください。';

  @override
  String get pluginsUninstall => 'アンインストール';

  @override
  String get pluginsUninstallTitle => 'プラグインをアンインストール';

  @override
  String pluginsUninstallBody(String name, String id) {
    return '「$name」($id) をアンインストールしますか？';
  }

  @override
  String get pluginsInstallFailed => 'インストールに失敗しました';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name はすでにインストールされています';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name をインストールしました';
  }

  @override
  String get storeTitle => 'プラグインマーケットプレイス';

  @override
  String get storeRefresh => 'カタログを更新';

  @override
  String get storeSubtitleLive => '公式およびコミュニティのプラグインをストアから直接配信します。';

  @override
  String get storeSubtitleCached => '最後にキャッシュされたカタログを表示しています。再接続して更新してください。';

  @override
  String get storeBadgeLive => 'ライブ';

  @override
  String get storeBadgeOffline => 'オフライン';

  @override
  String get storeSearchHint => 'プラグイン、発行者、ルートを検索…';

  @override
  String get storeAll => 'すべて';

  @override
  String get storeOfflineTitle => 'ROMéo はオフラインです';

  @override
  String get storeEmptyTitle => '公開されたプラグインはまだありません';

  @override
  String get storeNoMatchTitle => 'フィルターに一致するプラグインはありません';

  @override
  String get storeOfflineBody => 'ストアに接続できず、キャッシュもありません。接続を確認して更新してください。';

  @override
  String get storeEmptyBody => '新しいプラグインは頻繁に追加されます。またご確認ください。';

  @override
  String get storeNoMatchBody => '別の検索語またはカテゴリをお試しください。';

  @override
  String get storeVerifiedPublisher => '認証済み発行者';

  @override
  String get storeInstalled => 'インストール済み';

  @override
  String storeByPublisher(String name) {
    return '$name 作';
  }

  @override
  String storeCoreMin(String version) {
    return 'コア ≥ $version';
  }

  @override
  String get deepLinkTitle => 'リンクからプラグインをインストールしますか？';

  @override
  String get deepLinkBody =>
      'openrom:// リンクがプラグインをインストールしようとしています。続行する前に確認してください。';

  @override
  String get deepLinkPlugin => 'プラグイン';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'バージョン';

  @override
  String get deepLinkPublisher => '発行者';

  @override
  String get deepLinkCategory => 'カテゴリ';

  @override
  String get deepLinkRequiresCore => '必要なコア';

  @override
  String get deepLinkVerified => 'インストール前に、公開された SHA-256 とダウンロードを照合します。';

  @override
  String get deepLinkNotFoundTitle => 'プラグインが見つかりません';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'ID「$id」のプラグインはストアのカタログにありません。';
  }

  @override
  String get studioTitle => '.orplug ビルダースタジオ';

  @override
  String get studioIntro => '新しいプラグインを開始するか、既存のプロジェクトフォルダを開きます。';

  @override
  String get studioNew => '新規';

  @override
  String get studioOpen => '開く';

  @override
  String get studioRescan => 'プロジェクトを再スキャン';

  @override
  String get studioIdentity => '基本情報';

  @override
  String get studioPluginId => 'プラグイン ID';

  @override
  String get studioDisplayName => '表示名';

  @override
  String get studioVersion => 'バージョン (SemVer)';

  @override
  String get studioMinCore => '最小コアバージョン';

  @override
  String get studioCategory => 'カテゴリ';

  @override
  String get studioPublisher => '発行者';

  @override
  String get studioPublisherId => '発行者 ID';

  @override
  String get studioPublisherName => '発行者名';

  @override
  String get studioVerified => '認証済み';

  @override
  String get studioVerifiedTip => '認証済み発行者はストアで青いチェックが付きます';

  @override
  String get studioDescriptionRoutes => '説明とルート';

  @override
  String get studioDescription => '説明';

  @override
  String get studioRouteHint => 'ルートを追加（例: ISO -> WUA）';

  @override
  String get studioNoRoutes => 'ルートはまだありません。';

  @override
  String get studioBinaries => 'バイナリ';

  @override
  String get studioBinariesHelp =>
      'プラットフォームごとに実行ファイルを 1 つ添付します。SHA-256 ハッシュは保存時またはビルド時に自動計算されます。';

  @override
  String get studioNotSet => '未設定';

  @override
  String get studioReplace => '置き換え';

  @override
  String get studioExecutionArgs => '実行引数';

  @override
  String get studioPlaceholders =>
      'プレースホルダー: bin（実行ファイル）· in（入力）· out（出力）· outdir（出力フォルダ）· cue（CUE シート）';

  @override
  String get studioArgsTemplate => '引数テンプレート';

  @override
  String get studioBuild => 'ビルド';

  @override
  String get studioSaveManifest => 'マニフェストを保存';

  @override
  String get studioValidate => '検証';

  @override
  String get studioBuildPackage => '.orplug をビルド';

  @override
  String studioLastBuild(String path, String sha) {
    return '最終ビルド: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'マーケットプレイス JSON をコピー';

  @override
  String get studioMarketplaceCopied => 'マーケットプレイス JSON をコピーしました';

  @override
  String get studioManifestValid => 'マニフェストは有効です';

  @override
  String get studioValidationIssues => '検証の問題';

  @override
  String get studioBuiltTitle => '.orplug をビルドしました';

  @override
  String get studioArchive => 'アーカイブ';

  @override
  String get studioSize => 'サイズ';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes バイト';
  }

  @override
  String get studioMarketplaceEntry => 'マーケットプレイス項目（ストアのカタログに貼り付け）:';

  @override
  String get studioCopyJson => 'JSON をコピー';

  @override
  String get studioNewProjectTitle => 'プラグインの作成場所を選択';

  @override
  String get studioOpenProjectTitle => 'プラグインのプロジェクトフォルダを選択';

  @override
  String get studioDefaultName => 'マイツール';

  @override
  String get themeEditorTitle => 'テーマエディター';

  @override
  String get themeThemeName => 'テーマ名';

  @override
  String get themePickWallpaper => '壁紙を選択（GIF、PNG、JPG、WebP）';

  @override
  String get themePickDropzone => 'ドロップゾーンの画像を選択（GIF、PNG）';

  @override
  String get themePickFont => 'UI フォントを選択（TTF、OTF）';

  @override
  String get themeImportSkinBundle => '.orskin バンドルをインポート';

  @override
  String get themeExportSkinBundle => '.orskin バンドルをエクスポート';

  @override
  String get themeImportShort => '.orskin をインポート';

  @override
  String get themeExportShort => '.orskin をエクスポート';

  @override
  String themeImportFailed(String error) {
    return 'インポートに失敗しました: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'エクスポートに失敗しました: $error';
  }

  @override
  String themeImported(String name) {
    return 'スキン「$name」をインポートしました';
  }

  @override
  String themeExported(String path) {
    return '$path にエクスポートしました';
  }

  @override
  String get themePickColor => '色を選択';

  @override
  String get themeHue => '色相';

  @override
  String get themeSaturation => '彩度';

  @override
  String get themeValue => '明度';

  @override
  String get themeColors => '色';

  @override
  String get themeBackground => '背景';

  @override
  String get themeSurface => 'サーフェス';

  @override
  String get themeAccent => 'アクセント';

  @override
  String get themeTextPrimary => 'プライマリテキスト';

  @override
  String get themeTextSecondary => 'セカンダリテキスト';

  @override
  String get themeSidebarBg => 'サイドバー背景';

  @override
  String get themeCardBg => 'カード背景';

  @override
  String get themeTerminalBg => 'ターミナル背景';

  @override
  String get themeTerminalText => 'ターミナルテキスト';

  @override
  String get themeGeometry => 'スキンの形状と壁紙';

  @override
  String get themeCornerRadius => '角の半径';

  @override
  String get themeWallpaperOpacity => '壁紙の不透明度';

  @override
  String get themeWallpaperBlur => '壁紙のぼかし';

  @override
  String get themeChooseWallpaper => '壁紙を選択';

  @override
  String get themeChooseDropzone => 'ドロップゾーンを選択';

  @override
  String get themeChooseFont => 'フォントを選択';

  @override
  String get themeSidebarTabs => 'サイドバータブ';

  @override
  String get themeSidebarTabsHelp => 'タブのチェックを外すと、サイドバーとナビゲーションから非表示になります。';

  @override
  String get themeSaveTheme => 'テーマを保存';

  @override
  String get themeLivePreview => 'ライブプレビュー';

  @override
  String get settingsLanguage => '言語';

  @override
  String get settingsAudioCodec => 'CD オーディオコーデック (CHD)';

  @override
  String get settingsCodecFlac => '可逆 (FLAC) - 推奨';

  @override
  String get settingsCodecVorbis => '最大圧縮 (Vorbis)';

  @override
  String get settingsVerifySub => '新しく作成した CHD ファイルで chdman verify を実行します';

  @override
  String get settingsSameFolder => '元ファイルと同じフォルダ';

  @override
  String get settingsSelectDir => 'フォルダを選択...';

  @override
  String get settingsThemeSystem => 'システム';

  @override
  String get settingsThemeLight => 'ライト';

  @override
  String get settingsThemeDark => 'ダーク';

  @override
  String get settingsUpdateError => '更新の確認中にエラーが発生しました';

  @override
  String get settingsRaSaved => 'RetroAchievements の認証情報を保存しました';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Hasheous のハッシュ検索を有効にする';

  @override
  String get settingsHasheousSub =>
      'ROM の SHA-1 を hasheous.org に送信してゲームを識別します。既定では無効で、送信されるのはファイルのハッシュのみです。';

  @override
  String get batchTitle => 'バッチ完了！🎉';

  @override
  String batchSaved(String amount) {
    return '$amount 節約しました';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'ゲーム',
      one: 'ゲーム',
    );
    return '($percent 削減) $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'ファイル',
      one: 'ファイル',
    );
    return '$count $_temp0 を正常に処理しました！';
  }

  @override
  String get batchAwesome => 'すごい！';

  @override
  String get hasheousUnknown => '不明なタイトル';

  @override
  String hasheousMore(int count) {
    return '他 $count 件';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return '$source で確認済み';
  }

  @override
  String get hasheousNoMatch => '保存データベースに一致するものがありません。';

  @override
  String get toolsTabCue => 'CUE エディター';

  @override
  String get toolsTabRenamer => 'ROM リネーム';

  @override
  String get toolsTab1g1r => '1G1R クリーナー';

  @override
  String get toolsTabHasher => 'ROM ハッシュツール';

  @override
  String get toolsWatchTitle => 'フォルダ監視';

  @override
  String get toolsArcadeTitle => 'アーケード / MAME';

  @override
  String get toolsHasherIntro => 'CRC32、MD5、SHA-1、SHA-256 を 1 回のストリーム処理で計算します。';

  @override
  String get toolsHasherDrop => 'ROM をここにドラッグするか、クリックして参照';

  @override
  String get toolsChooseFile => 'ファイルを選択';

  @override
  String get toolsComputeHashes => 'ハッシュを計算';

  @override
  String get toolsResults => '結果';

  @override
  String get toolsCopyAll => 'すべてコピー';

  @override
  String get toolsFileSize => 'ファイルサイズ';

  @override
  String get toolsIdentifying => '識別中…';

  @override
  String get toolsIdentifyGame => 'ゲームを識別 (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'ファイルの SHA-1 を hasheous.org に送信します。設定 → オンライン機能 で有効にしてください。';

  @override
  String get toolsWatchStopped => '監視を停止しました。';

  @override
  String get toolsWatchNeedFolders => '先に入力フォルダと出力フォルダを選択してください。';

  @override
  String get toolsChooseFolder => 'フォルダを選択…';

  @override
  String get toolsWatchIntro => 'フォルダに追加された ROM を自動的に変換します。';

  @override
  String get toolsInputFolder => '入力フォルダ';

  @override
  String get toolsOutputFolder => '出力フォルダ';

  @override
  String get toolsTargetFormat => '対象形式';

  @override
  String get toolsDeleteSource => '変換後に元ファイルを削除';

  @override
  String get toolsStopWatching => '監視を停止';

  @override
  String get toolsStartWatching => '監視を開始';

  @override
  String get toolsActive => '有効';

  @override
  String get toolsLiveLog => 'ライブログ';

  @override
  String get toolsNoActivity => 'まだアクティビティはありません。';

  @override
  String themeSaved(String name) {
    return 'テーマ「$name」を保存しました！';
  }

  @override
  String get toolsClearCompleted => '完了した項目をクリア';

  @override
  String get toolsOpenCue => '.cue を開く';

  @override
  String get toolsSave => '保存';

  @override
  String get toolsSelectMameDat => 'MAME XML / DAT ファイルを選択';

  @override
  String get toolsNoDatSelected => 'DAT が選択されていません';

  @override
  String get toolsSelectArcadeRomsFolder => 'アーケード ROM フォルダを選択';

  @override
  String get toolsNoFolderSelected => 'フォルダが選択されていません';

  @override
  String get toolsAuditArcadeCollection => 'アーケードコレクションを監査';

  @override
  String get toolsArcadeIntro =>
      'アーケード ROM セットを MAME XML / Logiqx DAT と照合します — チップの CRC、BIOS / 親の依存関係、CHD イメージを確認します。';

  @override
  String get toolsArcadeManagerTitle => 'アーケード / MAME マネージャー';

  @override
  String get toolsAuditingCollection => 'コレクションを監査中…';

  @override
  String toolsAuditFailed(String error) {
    return '監査に失敗しました: $error';
  }

  @override
  String get toolsSelectFolder => 'フォルダを選択';

  @override
  String get toolsImportDat => 'DAT をインポート';

  @override
  String get toolsRomCollectionFolder => 'ROM コレクションフォルダ';

  @override
  String get toolsDatLibrary => 'DAT ライブラリ';

  @override
  String get toolsRomFolder => 'ROM フォルダ';

  @override
  String get toolsScan => 'スキャン';

  @override
  String get toolsDryRun => 'ドライラン';

  @override
  String get toolsDryRunPreview => 'ドライラン / プレビュー';

  @override
  String get toolsNoDatsImported =>
      'DAT がまだインポートされていません。No-Intro または Redump の DAT ファイルをインポートしてください。';

  @override
  String get toolsRegionPriorityOrder => 'リージョン優先順位';

  @override
  String get toolsDatImported => 'DAT をインポートしました';

  @override
  String toolsImportFailed(String error) {
    return 'インポートに失敗しました: $error';
  }

  @override
  String get toolsScanning => 'スキャン中...';

  @override
  String toolsScanFailed(String error) {
    return 'スキャンに失敗しました: $error';
  }

  @override
  String get toolsSimulating => 'シミュレーション中...';

  @override
  String get toolsRenaming => '名前を変更中...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count 個のファイルが名前変更されます（ドライラン）';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count 個のファイルの名前を変更しました';
  }

  @override
  String toolsRenameFailed(String error) {
    return '名前変更に失敗しました: $error';
  }

  @override
  String get toolsPreviewRename => '名前変更をプレビュー';

  @override
  String get toolsRename => '名前を変更';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return '結果: $matched 件一致 · $unmatched 件不一致';
  }

  @override
  String get toolsMissingChdDisks => '不足している CHD ディスク';

  @override
  String get toolsRequiredChdImage => '必要な CHD イメージ';

  @override
  String get settingsPerformance => 'パフォーマンス';

  @override
  String get settingsSimdMode => 'SIMD モード (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'SIMD 最適化された chdman ビルドで CHD の作成と抽出を高速化します。';

  @override
  String get settingsSimdModeInfoTooltip => 'SIMD モードについて';

  @override
  String get settingsSimdModeInfoBody =>
      'SIMD モードは x86_64 で別の chdman-simd ビルドを使用します。次の CHD ブロックを展開しながら現在のブロックをハッシュするトリプルバッファパイプライン、実行時ディスパッチの AVX2 と SHA-NI ハッシュ、zlib-ng の inflate、FLAC/LZMA のチューニングを追加します。CHD の作成と抽出は通常最大 ~3x 高速になり、.chd 出力はバイト単位で同一のままです。AVX2 や SHA-NI がない CPU は自動的に最適化された SSE2 パスを使用します。ARM64 の場合、または chdman-simd がインストールされていない場合、OpenROM は自動的に標準の chdman にフォールバックします。';

  @override
  String get pluginRunAction => '実行';

  @override
  String get pluginRunning => '実行中...';

  @override
  String pluginRunSuccess(String name) {
    return '$name が正常に完了しました';
  }

  @override
  String pluginRunFailed(String error) {
    return 'プラグインのアクションに失敗しました: $error';
  }

  @override
  String get pluginTrustVerified => '認証済み発行者';

  @override
  String get pluginTrustScript => 'スクリプトプラグイン — このデバイスでコードを実行します';

  @override
  String get pluginTrustUnverified => '未認証の発行者';

  @override
  String get pluginUiTitle => 'プラグイン';

  @override
  String get pluginUiDescription => 'フィールドを入力してアクションを実行します。';

  @override
  String get pluginUiSelectFile => 'ファイルを選択';

  @override
  String get pluginUiSelectFiles => 'ファイルを選択';

  @override
  String get pluginUiSaveFile => '出力ファイルを選択';

  @override
  String get pluginUiSelectFolder => 'フォルダを選択';

  @override
  String get pluginUiOutputDir => '出力フォルダ';

  @override
  String get pluginUiChooseOption => 'オプションを選択';

  @override
  String get pluginUiRequired => '必須';

  @override
  String get pluginUiRun => 'アクションを実行';

  @override
  String get pluginUiNoUi => 'このプラグインは UI を提供しません。';

  @override
  String get pluginUiRequiredFields => '先に必須フィールドを入力してください。';

  @override
  String get pluginUiLog => '出力';

  @override
  String pluginUiExitCode(int code) {
    return '終了コード: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'このプラグインは OpenROM のサンドボックス外でスクリプトを実行します。信頼できるプラグインのみ実行してください。';

  @override
  String pluginUiUnsupported(String type) {
    return '未対応の UI 要素: $type';
  }

  @override
  String get patcherOutputNaming => '出力名';

  @override
  String get patcherNamingSuffix => '接尾辞 (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'パッチのファイル名';

  @override
  String get patcherArchiveRom => 'アーカイブ — ROM はその場でパッチされます';

  @override
  String get patcherBatchBuild => 'バッチビルド';

  @override
  String get patcherBatchHint => '変更した ROM ごとに 1 つのパッチを作成';

  @override
  String get patcherBatchModified => '変更された ROM';

  @override
  String get patcherBatchAddFiles => 'ファイルを追加';

  @override
  String get patcherBatchEmpty => '変更された ROM はまだ追加されていません。';

  @override
  String get patcherBatchOutputDir => '出力フォルダ';

  @override
  String get patcherBatchRun => 'パッチをビルド';

  @override
  String get patcherBatchResults => 'バッチ結果';

  @override
  String patcherBatchSummary(int built, int failed) {
    return '成功: $built • 失敗: $failed';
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
  String get presetTitle => 'エミュレータプリセット';

  @override
  String get presetNone => 'なし';

  @override
  String get presetNoneDesc => '設定で選択した形式を使用します。';

  @override
  String get presetAuto => '自動（コンソールごとに最適）';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'PS2 ディスクイメージ -> DVD モードの CHD。ゲームごとに 1 ファイルで、PCSX2 で素早く閲覧できます。';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'PS1 ディスクイメージ -> CD モードの CHD。マルチディスクゲームには M3U プレイリストが付きます。';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'PSP ISO -> PPSSPP と PS Vita Adrenaline 用の 2048 バイトブロックの CSO。';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'GameCube と Wii のイメージ -> RVZ (zstd:5)。ISO より小さく、読み込みも高速です。';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc => 'コンソールごとの最適な形式で、EmuDeck/ES-DE フォルダにコピーします。';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc => 'コンソールごとの最適な形式で、RetroDECK フォルダにコピーします。';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc => 'コンソールごとの最適な形式で、Batocera フォルダにコピーします。';

  @override
  String get deleteSourceAfterConversion => '変換後に元ファイルを削除';

  @override
  String get settingsDeleteSourceSub => '整合性チェックに成功した場合のみ。';

  @override
  String get settingsDeleteSourceWarning =>
      '警告: 元ファイルは完全に削除されます。バックアップを保持してください。';

  @override
  String get syncTitle => '携帯機への同期';

  @override
  String get syncIntro =>
      '不足しているゲームだけを変換して SD カードや携帯機にコピーします。既存の対象ファイルはスキップされます。';

  @override
  String get syncSourceFolder => '元フォルダ';

  @override
  String get syncTargetFolder => '対象フォルダ（SD カード）';

  @override
  String get syncFrontend => 'フォルダ構成';

  @override
  String get syncPreset => 'プリセット';

  @override
  String get syncFrontendNone => 'フラット（コンソール別フォルダなし）';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'RetroAchievements 版を優先';

  @override
  String get syncRaPreferredSub => '重複したタイトルがある場合は、RA が認識する版を保持します。';

  @override
  String get syncVerifyAfter => '変換後に検証';

  @override
  String get syncVerifyAfterSub => '完了前に CHD/nintool の出力と CSO データを確認します。';

  @override
  String get syncDeleteSource => '同期後に元ファイルを削除';

  @override
  String get syncDeleteSourceSub => '整合性チェックに成功した場合のみ。';

  @override
  String get syncDeleteSourceWarning => '警告: 元ファイルは完全に削除されます。バックアップを保持してください。';

  @override
  String get syncEstimate => '見積もり';

  @override
  String get syncStart => '同期を開始';

  @override
  String get syncChooseFolders => '元フォルダと対象フォルダを選択してください。';

  @override
  String get syncPlanTitle => '同期プラン';

  @override
  String syncPlanScanned(String count) {
    return 'スキャンしたファイル: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return '必要: $required - 空き: $free';
  }

  @override
  String get syncNotEnoughSpace => '対象の空き容量が不足しています。';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return '変換: $converted - コピー: $copied - スキップ: $skipped - 失敗: $failed';
  }

  @override
  String get syncLastPlan => '前回の見積もり';

  @override
  String get syncDeleteConfirmTitle => '元ファイルを削除しますか？';

  @override
  String get syncDeleteConfirmBody =>
      '元ファイルは各出力が検証に合格した後にのみ削除されます。この操作は元に戻せません。';

  @override
  String get syncDeleteConfirmAction => '元ファイルを削除';

  @override
  String get cancel => 'キャンセル';

  @override
  String get close => '閉じる';
}
