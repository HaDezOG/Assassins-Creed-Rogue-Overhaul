enum Txt3 { SAFE = NALL, UPD, M_SAFE, M_UPFAIL, N7, D7, NFIN };
static const wchar_t *T3[][NFIN - NALL] = {
{L"Test without the mod",L"New version, download",L"The game also fails without the mod loaded. Check the saved game or the game files. Record:",L"The update could not be downloaded or verified. Nothing was changed.",L"Fast start",L"Skips the logo videos and the opening notice"},
{L"Probar sin mod",L"Nueva versión, descargar",L"El juego también falla sin el mod cargado. Revisa la partida o los archivos del juego. Registro:",L"No se pudo descargar o comprobar la actualización. No se cambió nada.",L"Inicio rápido",L"Salta los vídeos de logos y el aviso inicial"},
{L"Ohne Mod testen",L"Neue Version herunterladen",L"Das Spiel stürzt auch ohne geladene Mod ab. Prüfe den Spielstand oder die Spieldateien. Protokoll:",L"Das Update konnte nicht geladen oder geprüft werden. Nichts wurde geändert.",L"Schnellstart",L"Überspringt Logo-Videos und den Starthinweis"},
{L"Tester sans le mod",L"Nouvelle version, télécharger",L"Le jeu plante aussi sans le mod chargé. Vérifiez la partie ou les fichiers du jeu. Journal :",L"La mise à jour n'a pas pu être téléchargée ou vérifiée. Rien n'a changé.",L"Démarrage rapide",L"Passe les logos et l'avertissement initial"},
{L"Prova senza mod",L"Nuova versione, scarica",L"Il gioco si blocca anche senza la mod caricata. Controlla il salvataggio o i file del gioco. Registro:",L"Impossibile scaricare o verificare l'aggiornamento. Nulla è cambiato.",L"Avvio rapido",L"Salta i video dei loghi e l'avviso iniziale"},
{L"Testar sem o mod",L"Nova versão, baixar",L"O jogo também falha sem o mod carregado. Verifique o jogo salvo ou os arquivos do jogo. Registro:",L"Não foi possível baixar ou verificar a atualização. Nada foi alterado.",L"Início rápido",L"Pula os vídeos de logos e o aviso inicial"},
{L"Testen zonder mod",L"Nieuwe versie downloaden",L"Het spel crasht ook zonder geladen mod. Controleer de save of de spelbestanden. Logboek:",L"De update kon niet worden gedownload of gecontroleerd. Er is niets gewijzigd.",L"Snelle start",L"Slaat logovideo's en de openingsmelding over"},
{L"Test bez moda",L"Nowa wersja, pobierz",L"Gra zawiesza się także bez wczytanego moda. Sprawdź zapis lub pliki gry. Dziennik:",L"Nie udało się pobrać lub sprawdzić aktualizacji. Nic nie zmieniono.",L"Szybki start",L"Pomija filmy z logo i komunikat początkowy"},
{L"Проверить без мода",L"Новая версия, скачать",L"Игра падает и без загруженного мода. Проверьте сохранение или файлы игры. Журнал:",L"Не удалось скачать или проверить обновление. Ничего не изменено.",L"Быстрый запуск",L"Пропускает заставки и начальное предупреждение"},
{L"MODなしで試す",L"新しいバージョンをダウンロード",L"MODを読み込まなくてもゲームが落ちます。セーブまたはゲームファイルを確認してください。記録：",L"更新をダウンロードまたは確認できませんでした。何も変更していません。",L"クイック起動",L"ロゴ動画と最初の警告を省略"},
{L"모드 없이 테스트",L"새 버전 다운로드",L"모드를 불러오지 않아도 게임이 종료됩니다. 세이브나 게임 파일을 확인하세요. 기록:",L"업데이트를 다운로드하거나 확인하지 못했습니다. 변경된 내용은 없습니다.",L"빠른 시작",L"로고 영상과 시작 경고를 건너뜀"},
{L"不使用模組測試",L"有新版本，下載",L"未載入模組時遊戲同樣會當機。請檢查存檔或遊戲檔案。記錄：",L"無法下載或驗證更新。沒有任何變更。",L"快速啟動",L"略過標誌影片與開場警告"},
};
static_assert(sizeof T3 / sizeof *T3 == sizeof LANGS / sizeof *LANGS, "faltan idiomas");
