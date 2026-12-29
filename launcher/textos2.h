// Textos de la revision 19. Mismo orden de idiomas que LANGS.
enum Txt2 { PLAY = NTX, LOGS, REV, T_TOTAL, T_NOW, T_WAIT, M_ENDED, M_CRASH, M_NOSTART, NALL };
static const wchar_t *T2[][NALL - NTX] = {
{L"Play",L"Open logs folder",L"Revision",L"Time played",L"Playing",L"Waiting for the game",L"Session saved:",L"The game closed with an error. Everything needed to study it is here:",L"The game did not start. Try opening it from Steam or Ubisoft Connect."},
{L"Iniciar partida",L"Abrir registros",L"Revisión",L"Tiempo jugado",L"En partida",L"Esperando al juego",L"Partida registrada:",L"El juego se cerró con un error. Aquí queda todo lo necesario para estudiarlo:",L"El juego no arrancó. Prueba a abrirlo desde Steam o Ubisoft Connect."},
{L"Spielen",L"Protokolle öffnen",L"Revision",L"Spielzeit",L"Im Spiel",L"Warte auf das Spiel",L"Sitzung gespeichert:",L"Das Spiel wurde mit einem Fehler beendet. Alles Nötige zur Analyse liegt hier:",L"Das Spiel ist nicht gestartet. Öffne es über Steam oder Ubisoft Connect."},
{L"Jouer",L"Ouvrir les journaux",L"Révision",L"Temps de jeu",L"En jeu",L"En attente du jeu",L"Session enregistrée :",L"Le jeu s'est fermé avec une erreur. Tout le nécessaire pour l'étudier est ici :",L"Le jeu n'a pas démarré. Essayez depuis Steam ou Ubisoft Connect."},
{L"Gioca",L"Apri i registri",L"Revisione",L"Tempo di gioco",L"In gioco",L"In attesa del gioco",L"Sessione registrata:",L"Il gioco si è chiuso con un errore. Qui c'è tutto il necessario per studiarlo:",L"Il gioco non si è avviato. Prova da Steam o Ubisoft Connect."},
{L"Jogar",L"Abrir registros",L"Revisão",L"Tempo de jogo",L"Jogando",L"Aguardando o jogo",L"Sessão registrada:",L"O jogo fechou com um erro. Tudo o que é preciso para estudá-lo está aqui:",L"O jogo não iniciou. Tente abri-lo pela Steam ou pelo Ubisoft Connect."},
{L"Spelen",L"Logmap openen",L"Revisie",L"Speeltijd",L"In het spel",L"Wachten op het spel",L"Sessie opgeslagen:",L"Het spel sloot met een fout. Alles wat nodig is om die te onderzoeken staat hier:",L"Het spel is niet gestart. Probeer het via Steam of Ubisoft Connect."},
{L"Graj",L"Otwórz dzienniki",L"Rewizja",L"Czas gry",L"W grze",L"Oczekiwanie na grę",L"Sesja zapisana:",L"Gra zamknęła się z błędem. Wszystko, co potrzebne do analizy, jest tutaj:",L"Gra się nie uruchomiła. Spróbuj przez Steam lub Ubisoft Connect."},
{L"Играть",L"Открыть журналы",L"Ревизия",L"Время в игре",L"В игре",L"Ожидание игры",L"Сеанс записан:",L"Игра закрылась с ошибкой. Всё нужное для разбора здесь:",L"Игра не запустилась. Попробуйте открыть её через Steam или Ubisoft Connect."},
{L"プレイ",L"ログを開く",L"リビジョン",L"プレイ時間",L"プレイ中",L"ゲームを待っています",L"セッションを記録しました：",L"ゲームがエラーで終了しました。調査に必要な情報はここにあります：",L"ゲームが起動しませんでした。Steam または Ubisoft Connect から起動してください。"},
{L"게임 시작",L"로그 폴더 열기",L"리비전",L"플레이 시간",L"플레이 중",L"게임을 기다리는 중",L"세션 기록됨:",L"게임이 오류로 종료되었습니다. 분석에 필요한 내용은 여기에 있습니다:",L"게임이 시작되지 않았습니다. Steam이나 Ubisoft Connect에서 실행해 보세요."},
{L"開始遊戲",L"開啟記錄",L"修訂版",L"遊玩時間",L"遊戲中",L"正在等待遊戲",L"已記錄本次遊玩：",L"遊戲因錯誤而關閉。分析所需的資料都在這裡：",L"遊戲沒有啟動。請從 Steam 或 Ubisoft Connect 開啟。"},
};
static_assert(sizeof T2 / sizeof *T2 == sizeof LANGS / sizeof *LANGS, "faltan idiomas");
