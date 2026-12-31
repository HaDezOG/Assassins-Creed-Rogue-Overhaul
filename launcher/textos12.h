enum Txt12 { M_FUERA = NMAX11, NMAX12 }; // lo que se dice al apartar un componente retirado
static const wchar_t *T12[][NMAX12 - NMAX11] = {
{L"Sharp Textures is temporarily withdrawn while it is reviewed. Your copy is in _RogueOverhaul_backup, and Undo brings it back."},
{L"Sharp Textures (texturas nítidas) está retirado temporalmente mientras lo revisan. Tu copia está en _RogueOverhaul_backup, y Deshacer la devuelve."},
{L"Sharp Textures (scharfe Texturen) ist vorübergehend zurückgezogen, solange es geprüft wird. Deine Kopie liegt in _RogueOverhaul_backup, Rückgängig holt sie zurück."},
{L"Sharp Textures (textures nettes) est retiré temporairement pendant sa vérification. Votre copie est dans _RogueOverhaul_backup, et Annuler la rétablit."},
{L"Sharp Textures (texture nitide) è ritirato temporaneamente mentre viene verificato. La tua copia è in _RogueOverhaul_backup, e Annulla la ripristina."},
{L"Sharp Textures (texturas nítidas) foi retirado temporariamente enquanto é revisado. Sua cópia está em _RogueOverhaul_backup, e Desfazer a traz de volta."},
{L"Sharp Textures (scherpe texturen) is tijdelijk teruggetrokken tijdens de controle. Je kopie staat in _RogueOverhaul_backup, en Ongedaan maken zet hem terug."},
{L"Sharp Textures (ostre tekstury) wycofano tymczasowo na czas weryfikacji. Twoja kopia jest w _RogueOverhaul_backup, a Cofnij ją przywraca."},
{L"Sharp Textures (чёткие текстуры) временно убран, пока его проверяют. Ваша копия лежит в _RogueOverhaul_backup, отмена вернёт её."},
{L"Sharp Textures（くっきりテクスチャ）は確認が終わるまで一時的に取り下げています。お使いのコピーは _RogueOverhaul_backup にあり、「元に戻す」で復元できます。"},
{L"Sharp Textures(선명한 텍스처)는 검토가 끝날 때까지 잠시 내렸습니다. 기존 파일은 _RogueOverhaul_backup에 있으며, 실행 취소로 되돌릴 수 있습니다."},
{L"Sharp Textures（清晰材質）審查期間暫時下架。您的檔案在 _RogueOverhaul_backup，按「復原」即可還原。"},
};
static_assert(sizeof T12 / sizeof *T12 == sizeof LANGS / sizeof *LANGS, "faltan idiomas");
