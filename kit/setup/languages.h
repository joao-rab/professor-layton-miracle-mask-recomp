// UTF-8. Language codes persist in the setup INI. Same languages as the Tales of Hearts R kit's setup.
typedef struct {
    const wchar_t *code,*name,*title,*language,*files,*browse,*keep,*log,*copy,*copied,
        *start,*play,*open,*ready,*running,*done,*failed,*quit_q,*longpath,*idle,*auto_cc,*zig_q,*no_cc,
        *label[NF],*need[NF],*steps[5];
} Text;
static const Text languages[] = {
    {
        L"pt", L"Português (Brasil)", L"Instalação  ·  Professor Layton and the Miracle Mask", L"Idioma", L"Arquivos e pastas", L"Procurar", L"Manter os arquivos de build (cerca de 1 GB)", L"Registro", L"Copiar", L"Copiado", L"Instalar", L"Jogar", L"Abrir pasta", L"Pronto para instalar", L"Instalando…", L"Instalação concluída", L"Falha na instalação. Confira o registro.", L"Interromper a instalação e fechar?", L"Caminho muito longo.", L"Aguardando o início da instalação.", L"vazio: usa o Zig",
        L"Com o campo do compilador vazio, a instalação usa o Zig.\n\nBaixar o Zig (cerca de 100 MB, não precisa de instalação)? Ele é usado só nesta instalação e apagado no fim. Para usar o seu gcc ou clang, escolha-o no campo do compilador.",
        L"Nenhum compilador C encontrado. Escolha o clang.exe, gcc.exe ou zig.exe.",
        {L"Jogo  (.cci / .3ds decriptado)", L"Compilador C  (clang / gcc / zig)", L"Pasta de instalação"},
        {L"Escolha a sua cópia decriptada do jogo (.cci ou .3ds).", L"", L"Escolha a pasta de instalação."},
        {L"Verificando o jogo e o compilador", L"Copiando o programa e o jogo", L"Recompilando o jogo", L"Instalando o código e o cheat de 60 FPS", L"Organizando os arquivos"}
    },
    {
        L"en", L"English", L"Setup  ·  Professor Layton and the Miracle Mask", L"Language", L"Files and folders", L"Browse", L"Keep build files (about 1 GB)", L"Build log", L"Copy", L"Copied", L"Install", L"Play", L"Open folder", L"Ready to install", L"Installing…", L"Installation complete", L"Installation failed. Check the log.", L"Stop installation and close?", L"Path too long.", L"Waiting for installation to start.", L"empty: Zig will be used",
        L"With the compiler field empty, the setup uses Zig.\n\nDownload Zig (about 100 MB, needs no installing)? It is used for this install only and deleted at the end. To use your own gcc or clang, pick it in the compiler field.",
        L"No C compiler found. Choose clang.exe, gcc.exe or zig.exe.",
        {L"Game  (decrypted .cci / .3ds)", L"C compiler  (clang / gcc / zig)", L"Install folder"},
        {L"Choose your decrypted copy of the game (.cci or .3ds).", L"", L"Choose the install folder."},
        {L"Checking the game and the compiler", L"Copying the program and the game", L"Recompiling the game", L"Installing the code and the 60 FPS cheat", L"Cleaning up"}
    },
    {
        L"es", L"Español", L"Instalación  ·  Professor Layton and the Miracle Mask", L"Idioma", L"Archivos y carpetas", L"Buscar", L"Conservar los archivos de compilación (aprox. 1 GB)", L"Registro", L"Copiar", L"Copiado", L"Instalar", L"Jugar", L"Abrir carpeta", L"Listo para instalar", L"Instalando…", L"Instalación completada", L"Error de instalación. Revisa el registro.", L"¿Detener la instalación y cerrar?", L"Ruta demasiado larga.", L"Esperando el inicio de la instalación.", L"vacío: se usará Zig",
        L"Con el campo del compilador vacío, la instalación usa Zig.\n\n¿Descargar Zig (unos 100 MB, no necesita instalación)? Se usa solo en esta instalación y se borra al final. Para usar tu gcc o clang, elígelo en el campo del compilador.",
        L"No se encontró ningún compilador de C. Elige clang.exe, gcc.exe o zig.exe.",
        {L"Juego  (.cci / .3ds descifrado)", L"Compilador de C  (clang / gcc / zig)", L"Carpeta de instalación"},
        {L"Elige tu copia descifrada del juego (.cci o .3ds).", L"", L"Elige la carpeta de instalación."},
        {L"Comprobando el juego y el compilador", L"Copiando el programa y el juego", L"Recompilando el juego", L"Instalando el código y el truco de 60 FPS", L"Ordenando los archivos"}
    },
    {
        L"fr", L"Français", L"Installation  ·  Professor Layton and the Miracle Mask", L"Langue", L"Fichiers et dossiers", L"Parcourir", L"Garder les fichiers de compilation (environ 1 Go)", L"Journal", L"Copier", L"Copié", L"Installer", L"Jouer", L"Ouvrir le dossier", L"Prêt pour l’installation", L"Installation…", L"Installation terminée", L"Échec de l’installation. Consultez le journal.", L"Arrêter l’installation et fermer la fenêtre ?", L"Chemin trop long.", L"En attente du début de l’installation.", L"vide : Zig sera utilisé",
        L"Avec le champ du compilateur vide, l’installation utilise Zig.\n\nTélécharger Zig (environ 100 Mo, sans installation) ? Il ne sert qu’à cette installation et est supprimé à la fin. Pour utiliser votre gcc ou clang, choisissez-le dans le champ du compilateur.",
        L"Aucun compilateur C trouvé. Choisissez clang.exe, gcc.exe ou zig.exe.",
        {L"Jeu  (.cci / .3ds déchiffré)", L"Compilateur C  (clang / gcc / zig)", L"Dossier d’installation"},
        {L"Choisissez votre copie déchiffrée du jeu (.cci ou .3ds).", L"", L"Choisissez le dossier d’installation."},
        {L"Vérification du jeu et du compilateur", L"Copie du programme et du jeu", L"Recompilation du jeu", L"Installation du code et du code de triche 60 FPS", L"Rangement des fichiers"}
    },
    {
        L"de", L"Deutsch", L"Installation  ·  Professor Layton and the Miracle Mask", L"Sprache", L"Dateien und Ordner", L"Suchen", L"Build-Dateien behalten (etwa 1 GB)", L"Protokoll", L"Kopieren", L"Kopiert", L"Installieren", L"Spielen", L"Ordner öffnen", L"Bereit zur Installation", L"Installation läuft…", L"Installation abgeschlossen", L"Installation fehlgeschlagen. Protokoll prüfen.", L"Installation abbrechen und Fenster schließen?", L"Pfad zu lang.", L"Warten auf den Start der Installation.", L"leer: Zig wird verwendet",
        L"Ist das Compiler-Feld leer, verwendet die Installation Zig.\n\nZig herunterladen (etwa 100 MB, ohne Installation)? Es wird nur für diese Installation verwendet und am Ende gelöscht. Um deinen gcc oder clang zu verwenden, wähle ihn im Compiler-Feld.",
        L"Kein C-Compiler gefunden. Wähle clang.exe, gcc.exe oder zig.exe.",
        {L"Spiel  (entschlüsselte .cci / .3ds)", L"C-Compiler  (clang / gcc / zig)", L"Installationsordner"},
        {L"Wähle deine entschlüsselte Kopie des Spiels (.cci oder .3ds).", L"", L"Wähle den Installationsordner."},
        {L"Spiel und Compiler werden geprüft", L"Programm und Spiel werden kopiert", L"Spiel wird neu kompiliert", L"Code und 60-FPS-Cheat werden installiert", L"Dateien werden aufgeräumt"}
    },
    {
        L"it", L"Italiano", L"Installazione  ·  Professor Layton and the Miracle Mask", L"Lingua", L"File e cartelle", L"Sfoglia", L"Conserva i file di compilazione (circa 1 GB)", L"Registro", L"Copia", L"Copiato", L"Installa", L"Gioca", L"Apri cartella", L"Pronto per l’installazione", L"Installazione…", L"Installazione completata", L"Installazione non riuscita. Controlla il registro.", L"Interrompere l’installazione e chiudere?", L"Percorso troppo lungo.", L"In attesa dell’inizio dell’installazione.", L"vuoto: verrà usato Zig",
        L"Con il campo del compilatore vuoto, l’installazione usa Zig.\n\nScaricare Zig (circa 100 MB, senza installazione)? Viene usato solo per questa installazione ed eliminato alla fine. Per usare il tuo gcc o clang, sceglilo nel campo del compilatore.",
        L"Nessun compilatore C trovato. Scegli clang.exe, gcc.exe o zig.exe.",
        {L"Gioco  (.cci / .3ds decrittato)", L"Compilatore C  (clang / gcc / zig)", L"Cartella di installazione"},
        {L"Scegli la tua copia decrittata del gioco (.cci o .3ds).", L"", L"Scegli la cartella di installazione."},
        {L"Verifica del gioco e del compilatore", L"Copia del programma e del gioco", L"Ricompilazione del gioco", L"Installazione del codice e del trucco 60 FPS", L"Riordino dei file"}
    },
    {
        L"ja", L"日本語", L"セットアップ  ·  レイトン教授と奇跡の仮面", L"言語", L"ファイルとフォルダー", L"参照", L"ビルドファイルを残す（約 1 GB）", L"ビルドログ", L"コピー", L"コピー済み", L"インストール", L"プレイ", L"フォルダーを開く", L"インストールの準備ができました", L"インストール中…", L"インストール完了", L"インストール失敗。ログを確認してください。", L"インストールを中止して閉じますか？", L"パスが長すぎます。", L"インストールの開始を待っています。", L"空欄：Zig を使用",
        L"コンパイラー欄が空欄のときは Zig を使います。\n\nZig（約 100 MB、インストール不要）をダウンロードしますか？ このインストールにだけ使い、最後に削除します。自分の gcc や clang を使う場合は、コンパイラー欄で選んでください。",
        L"C コンパイラーが見つかりません。clang.exe、gcc.exe、zig.exe のいずれかを選んでください。",
        {L"ゲーム  （復号済み .cci / .3ds）", L"C コンパイラー  （clang / gcc / zig）", L"インストール先"},
        {L"復号済みのゲーム（.cci または .3ds）を選んでください。", L"", L"インストール先を選んでください。"},
        {L"ゲームとコンパイラーを確認中", L"プログラムとゲームをコピー中", L"ゲームを再コンパイル中", L"コードと 60 FPS チートをインストール中", L"ファイルを整理中"}
    }
};
#define LANGS ((int)(sizeof languages/sizeof languages[0]))
static const Text *T = languages + 1;
