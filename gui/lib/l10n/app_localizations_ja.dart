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
  String get appSubtitle => 'ユニバーサルROM変換スイート';

  @override
  String get convertButton => '変換';

  @override
  String convertButtonWithCount(int count) {
    return '変換 ($count個のファイル)';
  }

  @override
  String get dropZoneHint => 'ここにROMファイルをドラッグ＆ドロップ';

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
  String get compressionHigh => '高圧縮';

  @override
  String get compressionMax => '最大';

  @override
  String get postProcessing => '後処理';

  @override
  String get verifyAfterConversion => '変換後に検証する';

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
  String get aboutScreen => '情報';

  @override
  String get themeScreen => 'テーマ';

  @override
  String get errorCoreNotFound =>
      'openrom-core が見つかりません。完全なZIPファイルを再ダウンロードしてください。';

  @override
  String get errorUnsupportedFormat => 'このファイル形式はサポートされていません。';

  @override
  String get errorDiskSpace => '変換に必要なディスク容量が不足しています。';

  @override
  String get errorToolFailed => '変換ツール (chdman/maxcso) が予期せず終了しました。';

  @override
  String get errorConversionFailed => '変換に失敗しました。ROMファイルが破損している可能性があります。';

  @override
  String get errorFileNotFound => '入力ファイルが移動または削除されました。';

  @override
  String get errorOutputDirNotFound => '選択された出力フォルダが存在しません。';

  @override
  String get errorPermissionDenied => '出力フォルダへの書き込み権限がありません。';

  @override
  String get errorCorruptedFile => 'ファイルが破損しているか0バイトです。';

  @override
  String get errorUnknown => '予期しないエラーが発生しました。';

  @override
  String get errorDetailsLabel => '詳細';

  @override
  String get errorSandboxPermissionTitle => 'Flatpak の権限が必要です';

  @override
  String get errorSandboxPermission =>
      'OpenROM は Flatpak サンドボックス内でこのパスを読み取れません。Flatseal でこのフォルダーへのアクセスを許可してから、もう一度お試しください。';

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
  String get patcherTitle => 'ROMパッチャー';

  @override
  String get patcherRomFile => 'ROMファイル';

  @override
  String get patcherPatchFile => 'パッチファイル';

  @override
  String get patcherOutputFile => '出力ファイル';

  @override
  String get patcherSameFolder => 'ROMと同じフォルダ';

  @override
  String get patcherIgnoreChecksum => 'チェックサムエラーを無視';

  @override
  String get patcherApplyButton => 'パッチを適用';

  @override
  String get patcherSuccess => 'パッチの適用に成功しました！';

  @override
  String get patcherFormat => 'フォーマット';

  @override
  String get patcherChecksumPassed => '合格';

  @override
  String get patcherChecksumSkipped => 'スキップ';

  @override
  String get patcherQueueTab => 'パッチキュー';

  @override
  String get patcherQueueAddPatch => 'パッチを追加';

  @override
  String get patcherQueueEmpty => 'パッチを追加して順番に適用します。';

  @override
  String get patcherQueueApplyButton => 'キューを適用';

  @override
  String patcherQueueSuccess(int count) {
    return '$count 件のパッチを適用しました';
  }

  @override
  String get patcherQueueRemove => '削除';

  @override
  String get patcherQueueMoveUp => '上へ';

  @override
  String get patcherQueueMoveDown => '下へ';

  @override
  String get patcherQueueOverwrite => '元の ROM を上書き';

  @override
  String get patcherDropHint => 'ここにROMとパッチファイルをドロップ';

  @override
  String get toolsTitle => 'ツール';

  @override
  String get compressorTitle => 'ROM 圧縮ツール';

  @override
  String get compressorAddFiles => 'ファイルを追加';

  @override
  String get compressorAddFolder => 'フォルダを追加';

  @override
  String get compressorOutputFormat => '出力フォーマット';

  @override
  String get compressorLevel => '圧縮レベル';

  @override
  String get compressorLevelFast => '高速';

  @override
  String get compressorLevelNormal => '標準';

  @override
  String get compressorLevelUltra => '最高';

  @override
  String get compressorDeleteSource => '完了後に元ファイルを削除';

  @override
  String get compressorSameFolder => '元ファイルと同じフォルダ';

  @override
  String compressorButton(int count) {
    return '圧縮 ($count 個のファイル)';
  }

  @override
  String get compressorSkipped => 'スキップ (圧縮済み)';

  @override
  String get m3uTitle => 'M3U プレイリスト生成';

  @override
  String get m3uDropHint => 'ディスクファイルをここにドロップ';

  @override
  String get m3uOutputLabel => '出力フォルダ';

  @override
  String get m3uButton => 'M3U を生成';

  @override
  String m3uSuccess(String filename) {
    return '作成完了: $filename';
  }

  @override
  String get cueGeneratorTitle => 'CUE 生成';

  @override
  String get cueGeneratorBinFile => 'BIN ファイル';

  @override
  String get cueGeneratorDetectedMode => '検出されたモード';

  @override
  String get cueGeneratorButton => 'CUE を生成';

  @override
  String cueGeneratorSuccess(String filename) {
    return '作成完了: $filename';
  }

  @override
  String get binMergerTitle => 'BIN 結合';

  @override
  String get binMergerCueFile => 'CUE ファイル (マルチトラック)';

  @override
  String binMergerDetected(int count) {
    return '検出: $count 個の BIN ファイル';
  }

  @override
  String get binMergerButton => 'BIN を結合';

  @override
  String binMergerSuccess(String filename) {
    return '結合完了: $filename';
  }

  @override
  String get headerRemoverTitle => 'ヘッダー削除';

  @override
  String get headerRemoverSystem => 'システム';

  @override
  String get headerRemoverFound => 'ヘッダー検出';

  @override
  String get headerRemoverNotFound => 'ヘッダーなし';

  @override
  String get headerRemoverConfidence => '信頼度';

  @override
  String get headerRemoverBackup => 'バックアップを保持 (.bak)';

  @override
  String get headerRemoverButton => 'ヘッダーを削除';

  @override
  String headerRemoverSuccess(String filename) {
    return 'クリーン ROM: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'コピアヘッダーは検出されませんでした。';

  @override
  String get onlineFeaturesSection => 'オンライン機能';

  @override
  String get onlineFeaturesSub => 'すべての機能はオプトインです。同意なしにデータが収集されることはありません。';

  @override
  String get autoUpdateTitle => '自動的に更新を確認する';

  @override
  String get autoUpdateSub => '起動時にGitHubで新しいバージョンを確認します';

  @override
  String get autoUpdateCheckNow => '今すぐ確認';

  @override
  String autoUpdateUpToDate(String version) {
    return '最新バージョンです ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return '利用可能なアップデート: v$version';
  }

  @override
  String get autoUpdateDownload => 'ダウンロード';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'RetroAchievements ハッシュチェックを有効化';

  @override
  String get raEnabledSub => '読み込む前にROMがサポートされているか確認します';

  @override
  String get raUsername => 'ユーザー名';

  @override
  String get raApiKey => 'APIキー';

  @override
  String get raApiKeyHint => 'retroachievements.org/settings でキーを取得';

  @override
  String get raHashChecking => 'ハッシュをチェック中...';

  @override
  String raHashFound(String title, int count) {
    return '✅ サポート済み — $title ($count 実績)';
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
  String get mediaTypeTitle => '認識できないメディア種別';

  @override
  String mediaTypeBody(String file) {
    return '認識できないメディア種別です。このゲームは CD ですか、DVD ですか？\n\nファイル: $file';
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
  String get pluginsDropTitle => 'ここに .orplug アーカイブをドラッグ＆ドロップ';

  @override
  String get pluginsDropSubtitle => 'カスタム ROM ツール、拡張機能、フォーマットをインストール';

  @override
  String get pluginsBrowse => '.orplug ファイルを参照';

  @override
  String pluginsInstalledHeading(int count) {
    return 'インストール済みプラグイン ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'プラグインはまだインストールされていません';

  @override
  String get pluginsEmptyBody =>
      '上に .orplug パッケージをドロップするか、ストアでコミュニティプラグインを探してください。';

  @override
  String get pluginsUninstall => 'アンインストール';

  @override
  String get pluginsUninstallTitle => 'プラグインをアンインストール';

  @override
  String pluginsUninstallBody(String name, String id) {
    return '「$name」($id) をアンインストールしてもよろしいですか？';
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
  String get storeSubtitleLive => '公式およびコミュニティのプラグインをストアからライブ配信しています。';

  @override
  String get storeSubtitleCached => '最後にキャッシュされたカタログを表示しています。再接続して更新してください。';

  @override
  String get storeBadgeLive => 'ライブ';

  @override
  String get storeBadgeOffline => 'オフライン';

  @override
  String get storeSearchHint => 'プラグイン、発行元、ルートを検索…';

  @override
  String get storeAll => 'すべて';

  @override
  String get storeOfflineTitle => 'ROMéo はオフラインです';

  @override
  String get storeEmptyTitle => '公開されているプラグインはまだありません';

  @override
  String get storeNoMatchTitle => 'フィルターに一致するプラグインはありません';

  @override
  String get storeOfflineBody => 'ストアに接続できず、キャッシュもありません。接続を確認して更新してください。';

  @override
  String get storeEmptyBody => '新しいプラグインは頻繁に追加されます。またお越しください。';

  @override
  String get storeNoMatchBody => '別の検索語またはカテゴリをお試しください。';

  @override
  String get storeVerifiedPublisher => '認証済み発行元';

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
  String get deepLinkPublisher => '発行元';

  @override
  String get deepLinkCategory => 'カテゴリ';

  @override
  String get deepLinkRequiresCore => '必要なコア';

  @override
  String get deepLinkVerified => 'インストール前に、ダウンロードが公開された SHA-256 と照合されます。';

  @override
  String get deepLinkNotFoundTitle => 'プラグインが見つかりません';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'ID「$id」のプラグインはストアカタログに見つかりませんでした。';
  }

  @override
  String get studioTitle => 'ビジュアル .orplug ビルダースタジオ';

  @override
  String get studioIntro => '新しいプラグインを開始するか、既存のプロジェクトフォルダーを開きます。';

  @override
  String get studioNew => '新規';

  @override
  String get studioOpen => '開く';

  @override
  String get studioRescan => 'プロジェクトを再スキャン';

  @override
  String get studioIdentity => '識別情報';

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
  String get studioPublisher => '発行元';

  @override
  String get studioPublisherId => '発行元 ID';

  @override
  String get studioPublisherName => '発行元名';

  @override
  String get studioVerified => '認証済み';

  @override
  String get studioVerifiedTip => '認証済み発行元はストアで青いチェックが付きます';

  @override
  String get studioDescriptionRoutes => '説明とルート';

  @override
  String get studioDescription => '説明';

  @override
  String get studioRouteHint => 'ルートを追加 (例: ISO -> WUA)';

  @override
  String get studioNoRoutes => 'ルートはまだありません。';

  @override
  String get studioBinaries => 'バイナリ';

  @override
  String get studioBinariesHelp =>
      'プラットフォームごとに実行ファイルを1つ添付してください。保存またはビルド時に SHA-256 ハッシュが自動計算されます。';

  @override
  String get studioNotSet => '未設定';

  @override
  String get studioReplace => '置換';

  @override
  String get studioExecutionArgs => '実行引数';

  @override
  String get studioPlaceholders =>
      'プレースホルダー: bin (実行ファイル) · in (入力) · out (出力) · outdir (出力ディレクトリ) · cue (CUE シート)';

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
  String get studioMarketplaceEntry => 'マーケットプレイス項目 (ストアカタログに貼り付け):';

  @override
  String get studioCopyJson => 'JSON をコピー';

  @override
  String get studioNewProjectTitle => 'プラグインを作成する場所を選択';

  @override
  String get studioOpenProjectTitle => 'プラグインプロジェクトのフォルダーを選択';

  @override
  String get studioDefaultName => 'マイツール';

  @override
  String get themeEditorTitle => 'テーマエディター';

  @override
  String get themeThemeName => 'テーマ名';

  @override
  String get themePickWallpaper => '壁紙を選択 (GIF、PNG、JPG、WebP)';

  @override
  String get themePickDropzone => 'ドロップゾーンの画像を選択 (GIF または PNG)';

  @override
  String get themePickFont => 'UI フォントを選択 (TTF または OTF)';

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
  String get settingsCodecFlac => 'ロスレス (FLAC) - 推奨';

  @override
  String get settingsCodecVorbis => '最大圧縮 (Vorbis)';

  @override
  String get settingsVerifySub => '新しく作成した CHD ファイルで chdman verify を実行します';

  @override
  String get settingsSameFolder => 'ソースファイルと同じフォルダー';

  @override
  String get settingsSelectDir => 'ディレクトリを選択...';

  @override
  String get settingsThemeSystem => 'システム';

  @override
  String get settingsThemeLight => 'ライト';

  @override
  String get settingsThemeDark => 'ダーク';

  @override
  String get settingsUpdateError => 'アップデートの確認中にエラーが発生しました';

  @override
  String get settingsRaSaved => 'RetroAchievements の認証情報を保存しました';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Hasheous ハッシュ検索を有効にする';

  @override
  String get settingsHasheousSub =>
      'ROM の SHA-1 を hasheous.org に送信してゲームを識別します。デフォルトではオフで、送信されるのはファイルのハッシュのみです。';

  @override
  String get batchTitle => 'バッチ完了！ 🎉';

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
    return '$count $_temp0 すべて正常に処理されました！';
  }

  @override
  String get batchAwesome => '素晴らしい！';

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
  String get hasheousNoMatch => '保存データベースに一致するものは見つかりませんでした。';

  @override
  String get toolsTabCue => 'CUE エディター';

  @override
  String get toolsTabRenamer => 'ROM リネーマー';

  @override
  String get toolsTab1g1r => '1G1R クリーナー';

  @override
  String get toolsTabHasher => 'ROM ハッシャー';

  @override
  String get toolsWatchTitle => 'フォルダー監視';

  @override
  String get toolsArcadeTitle => 'アーケード / MAME';

  @override
  String get toolsHasherIntro => 'CRC32、MD5、SHA-1、SHA-256 を1回のストリーミングパスで計算します。';

  @override
  String get toolsHasherDrop => 'ここに ROM をドラッグ＆ドロップするか、クリックして参照';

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
      'ファイルの SHA-1 を hasheous.org に送信します。設定 → オンライン機能で有効にしてください。';

  @override
  String get toolsWatchStopped => '監視を停止しました。';

  @override
  String get toolsWatchNeedFolders => '先に入力フォルダーと出力フォルダーの両方を選択してください。';

  @override
  String get toolsChooseFolder => 'フォルダーを選択…';

  @override
  String get toolsWatchIntro => 'フォルダーに到着した ROM を自動的に変換します。';

  @override
  String get toolsInputFolder => '入力フォルダー';

  @override
  String get toolsOutputFolder => '出力フォルダー';

  @override
  String get toolsTargetFormat => '変換先フォーマット';

  @override
  String get toolsDeleteSource => '変換後にソースを削除';

  @override
  String get toolsStopWatching => '監視を停止';

  @override
  String get toolsStartWatching => '監視を開始';

  @override
  String get toolsActive => 'アクティブ';

  @override
  String get toolsLiveLog => 'ライブログ';

  @override
  String get toolsNoActivity => 'まだアクティビティはありません。';

  @override
  String themeSaved(String name) {
    return 'テーマ「$name」を保存しました！';
  }

  @override
  String get toolsClearCompleted => '完了済みをクリア';

  @override
  String get toolsOpenCue => '.cue を開く';

  @override
  String get toolsSave => '保存';

  @override
  String get toolsSelectMameDat => 'MAME XML / DAT ファイルを選択';

  @override
  String get toolsNoDatSelected => 'DAT が選択されていません';

  @override
  String get toolsSelectArcadeRomsFolder => 'アーケード ROM フォルダーを選択';

  @override
  String get toolsNoFolderSelected => 'フォルダーが選択されていません';

  @override
  String get toolsAuditArcadeCollection => 'アーケードコレクションを監査';

  @override
  String get toolsArcadeIntro =>
      'MAME XML / Logiqx DAT に対してアーケード ROM セットを監査します。チップ CRC、BIOS / 親セットの依存関係、CHD イメージを確認します。';

  @override
  String get toolsArcadeManagerTitle => 'アーケード / MAME マネージャー';

  @override
  String get toolsAuditingCollection => 'コレクションを監査中…';

  @override
  String toolsAuditFailed(String error) {
    return '監査に失敗しました: $error';
  }

  @override
  String get toolsSelectFolder => 'フォルダーを選択';

  @override
  String get toolsImportDat => 'DAT をインポート';

  @override
  String get toolsRomCollectionFolder => 'ROM コレクションフォルダー';

  @override
  String get toolsDatLibrary => 'DAT ライブラリ';

  @override
  String get toolsRomFolder => 'ROM フォルダー';

  @override
  String get toolsScan => 'スキャン';

  @override
  String get toolsDryRun => 'ドライラン';

  @override
  String get toolsDryRunPreview => 'ドライラン / プレビュー';

  @override
  String get toolsNoDatsImported =>
      'DAT はまだインポートされていません。No-Intro または Redump の DAT ファイルをインポートしてください。';

  @override
  String get toolsRegionPriorityOrder => 'リージョン優先順位';

  @override
  String get toolsDatImported => 'DAT を正常にインポートしました';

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
  String get toolsRenaming => '名前変更中...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count ファイルが名前変更されます (ドライラン)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count ファイルを正常に名前変更しました';
  }

  @override
  String toolsRenameFailed(String error) {
    return '名前変更に失敗しました: $error';
  }

  @override
  String get toolsPreviewRename => '名前変更をプレビュー';

  @override
  String get toolsRename => '名前変更';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return '結果: $matched 件一致 · $unmatched 件不一致';
  }

  @override
  String get toolsMissingChdDisks => '不足している CHD ディスク';

  @override
  String get toolsRequiredChdImage => '必須の CHD イメージ';

  @override
  String get settingsPerformance => 'パフォーマンス';

  @override
  String get settingsSimdMode => 'SIMDモード（Turbo CHD）';

  @override
  String get settingsSimdModeSub => 'SIMD最適化されたchdmanビルドでCHDの作成と抽出を高速化します。';

  @override
  String get settingsSimdModeInfoTooltip => 'SIMDモードについて';

  @override
  String get settingsSimdModeInfoBody =>
      'SIMDモードはx86_64上で別個のchdman-simdビルドを使用します。次のCHDハンクを展開しながら現在のハンクをハッシュ化するトリプルバッファパイプライン、実行時ディスパッチのAVX2およびSHA-NIハッシュ、zlib-ng inflate、FLAC/LZMAの調整を追加します。CHDの作成と抽出は通常約~3x高速になり、.chd出力はバイト単位で同一のままです。AVX2やSHA-NIを搭載しないCPUは最適化されたSSE2コードパスを自動的に使用します。ARM64では、またはchdman-simdがインストールされていない場合、OpenROMは自動的に標準のchdmanバイナリにフォールバックします。';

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
    return 'プラグインの操作に失敗しました: $error';
  }

  @override
  String get pluginTrustVerified => '確認済みの発行者';

  @override
  String get pluginTrustScript => 'スクリプトプラグイン — このデバイスでコードを実行します';

  @override
  String get pluginTrustUnverified => '未確認の発行者';

  @override
  String get pluginUiTitle => 'プラグイン';

  @override
  String get pluginUiDescription => 'フィールドを入力して操作を実行してください。';

  @override
  String get pluginUiSelectFile => 'ファイルを選択';

  @override
  String get pluginUiSelectFiles => 'ファイルを選択';

  @override
  String get pluginUiSaveFile => '出力ファイルを選択';

  @override
  String get pluginUiSelectFolder => 'フォルダーを選択';

  @override
  String get pluginUiOutputDir => '出力フォルダー';

  @override
  String get pluginUiChooseOption => 'オプションを選択';

  @override
  String get pluginUiRequired => '必須';

  @override
  String get pluginUiRun => '操作を実行';

  @override
  String get pluginUiNoUi => 'このプラグインには UI がありません。';

  @override
  String get pluginUiRequiredFields => '必須フィールドを入力してください。';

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
  String get patcherNamingPatch => 'パッチファイル名';

  @override
  String get patcherArchiveRom => 'アーカイブ — ROM はその場でパッチされます';

  @override
  String get patcherBatchBuild => 'バッチ作成';

  @override
  String get patcherBatchHint => '変更済み ROM ごとに 1 つのパッチを作成';

  @override
  String get patcherBatchModified => '変更済み ROM';

  @override
  String get patcherBatchAddFiles => 'ファイルを追加';

  @override
  String get patcherBatchEmpty => '変更済み ROM はまだ追加されていません。';

  @override
  String get patcherBatchOutputDir => '出力フォルダー';

  @override
  String get patcherBatchRun => 'パッチを作成';

  @override
  String get patcherBatchResults => 'バッチ結果';

  @override
  String patcherBatchSummary(int built, int failed) {
    return '作成: $built • 失敗: $failed';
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
  String get deleteSourceAfterConversion => '変換後に元ファイルを削除';

  @override
  String get settingsDeleteSourceSub =>
      'Only after a successful integrity check.';

  @override
  String get settingsDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncTitle => '携帯機シンク';

  @override
  String get syncIntro =>
      'Convert and copy only the missing games to an SD card or handheld. Existing target files are skipped.';

  @override
  String get syncSourceFolder => 'ソースフォルダ';

  @override
  String get syncTargetFolder => 'ターゲットフォルダ（SDカード）';

  @override
  String get syncFrontend => 'フォルダ構成';

  @override
  String get syncPreset => 'プリセット';

  @override
  String get syncFrontendNone => 'Flat (no console folders)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'RetroAchievements対応版を優先';

  @override
  String get syncRaPreferredSub =>
      'When duplicate titles exist, keep the edition RA recognises.';

  @override
  String get syncVerifyAfter => '変換後に検証';

  @override
  String get syncVerifyAfterSub =>
      'Checks CHD/nintool output and CSO data before finishing.';

  @override
  String get syncDeleteSource => 'シンク後に元ファイルを削除';

  @override
  String get syncDeleteSourceSub => 'Only after a successful integrity check.';

  @override
  String get syncDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncEstimate => '見積もり';

  @override
  String get syncStart => 'シンク開始';

  @override
  String get syncChooseFolders => 'Choose a source folder and a target folder.';

  @override
  String get syncPlanTitle => 'シンク計画';

  @override
  String syncPlanScanned(String count) {
    return 'Files scanned: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Required: $required - Free: $free';
  }

  @override
  String get syncNotEnoughSpace => 'ターゲットの空き容量が不足しています。';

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
  String get cancel => 'キャンセル';

  @override
  String get close => '閉じる';
}
