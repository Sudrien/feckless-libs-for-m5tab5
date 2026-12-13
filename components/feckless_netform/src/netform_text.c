/*
 * netform_text.c -- the form's words in the seven languages Spurious,
 * Defeatist and Errant Moving Map draw (9035). From Defeatist's
 * translations of its netform.c (its i18n YAML at 637d982), less "the
 * player" in two. See netform_text.h.
 *
 * SPDX-License-Identifier: MIT
 */
#include "netform_text.h"

#include <string.h>

#include "netform.h"

static int s_lang;                          /* netform_text_langs' index */

const char *const netform_text_langs[NETFORM_TEXT_LANGS] = {
    "en", "es", "fr", "it", "ja", "pt", "zh-CN",
};

const netform_text_row_t netform_text_rows[] = {
    { {
        "Add a network",
        "Añadir red",
        "Ajouter un réseau",
        "Aggiungi rete",
        "ネットワーク追加",
        "Adicionar rede",
        "添加网络",
    } },
    { {
        "Scanning…",
        "Buscando…",
        "Recherche…",
        "Ricerca…",
        "スキャン中…",
        "Buscando…",
        "正在扫描…",
    } },
    { {
        "open",
        "abierta",
        "ouvert",
        "aperta",
        "オープン",
        "aberta",
        "开放",
    } },
    { {
        "Open networks are not supported yet.",
        "Las redes abiertas aún no son compatibles.",
        "Les réseaux ouverts ne sont pas encore pris en charge.",
        "Le reti aperte non sono ancora supportate.",
        "パスワードなしのネットワークにはまだ対応していません。",
        "Redes abertas ainda não são suportadas.",
        "暂不支持开放网络。",
    } },
    { {
        "Could not scan. Is Wi-Fi on?",
        "No se pudo buscar. ¿Está el Wi-Fi encendido?",
        "Recherche impossible. Le Wi-Fi est-il activé ?",
        "Scansione non riuscita. Il Wi-Fi è acceso?",
        "スキャンできません。Wi-Fi はオン？",
        "Não foi possível buscar. O Wi-Fi está ligado?",
        "无法扫描。Wi-Fi 已开启吗？",
    } },
    { {
        "No networks heard. Scan again, or type a hidden one's name.",
        "No se oye ninguna red. Busca otra vez o escribe el nombre de una oculta.",
        "Aucun réseau capté. Relancez la recherche ou tapez le nom d'un réseau masqué.",
        "Nessuna rete rilevata. Riprova o digita il nome di una rete nascosta.",
        "ネットワークが見つかりません。再スキャンか、非公開ネットワーク名を入力。",
        "Nenhuma rede encontrada. Busque de novo ou digite o nome de uma oculta.",
        "未发现网络。请重新扫描，或输入隐藏网络的名称。",
    } },
    { {
        "Tap a network, then type its password.",
        "Toca una red y escribe su contraseña.",
        "Touchez un réseau, puis tapez son mot de passe.",
        "Tocca una rete, poi digita la password.",
        "ネットワークをタップし、パスワードを入力。",
        "Toque numa rede e digite a senha.",
        "点选一个网络，再输入密码。",
    } },
    { {
        "Cancel",
        "Cancelar",
        "Annuler",
        "Annulla",
        "キャンセル",
        "Cancelar",
        "取消",
    } },
    { {
        "Scan again",
        "Buscar otra vez",
        "Rechercher à nouveau",
        "Riprova scansione",
        "再スキャン",
        "Buscar de novo",
        "重新扫描",
    } },
    { {
        "Other network",
        "Otra red",
        "Autre réseau",
        "Altra rete",
        "他のネットワーク",
        "Outra rede",
        "其他网络",
    } },
    { {
        "Network",
        "Red",
        "Réseau",
        "Rete",
        "ネットワーク",
        "Rede",
        "网络",
    } },
    { {
        "Password",
        "Contraseña",
        "Mot de passe",
        "Password",
        "パスワード",
        "Senha",
        "密码",
    } },
    { {
        "Hide",
        "Ocultar",
        "Masquer",
        "Nascondi",
        "隠す",
        "Ocultar",
        "隐藏",
    } },
    { {
        "Show",
        "Mostrar",
        "Afficher",
        "Mostra",
        "表示",
        "Mostrar",
        "显示",
    } },
    { {
        "A network name is 1 to 32 characters.",
        "Un nombre de red tiene de 1 a 32 caracteres.",
        "Un nom de réseau fait de 1 à 32 caractères.",
        "Un nome di rete ha da 1 a 32 caratteri.",
        "ネットワーク名は1～32文字です。",
        "Um nome de rede tem de 1 a 32 caracteres.",
        "网络名称为 1 到 32 个字符。",
    } },
    { {
        "A Wi-Fi password is 8 to 63 characters, or 64 hex digits.",
        "Una contraseña Wi-Fi tiene de 8 a 63 caracteres, o 64 dígitos hexadecimales.",
        "Un mot de passe Wi-Fi fait de 8 à 63 caractères, ou 64 chiffres hexadécimaux.",
        "Una password Wi-Fi ha da 8 a 63 caratteri, o 64 cifre esadecimali.",
        "Wi-Fiのパスワードは8～63文字、または16進数64桁です。",
        "Uma senha de Wi-Fi tem de 8 a 63 caracteres, ou 64 dígitos hexadecimais.",
        "Wi-Fi 密码为 8 到 63 个字符，或 64 位十六进制数字。",
    } },
    { {
        "The password has a character a Wi-Fi password cannot have -- often a phone's smart punctuation. Retype it with that turned off.",
        "La contraseña tiene un carácter que una contraseña Wi-Fi no admite; suele ser la puntuación inteligente del teléfono. Vuelve a escribirla con eso desactivado.",
        "Le mot de passe contient un caractère interdit en Wi-Fi, souvent la ponctuation intelligente du téléphone. Ressaisissez-le après l'avoir désactivée.",
        "La password ha un carattere non ammesso in una password Wi-Fi, spesso la punteggiatura intelligente del telefono. Riscrivila dopo averla disattivata.",
        "パスワードにWi-Fiのパスワードに使えない文字があります。多くはスマホのスマート句読点です。オフにして入力し直してください。",
        "A senha tem um caractere que uma senha de Wi-Fi não aceita; geralmente é a pontuação inteligente do celular. Digite de novo com isso desligado.",
        "密码中有 Wi-Fi 密码不能使用的字符——通常是手机的智能标点。请关闭后重新输入。",
    } },
    { {
        "Trying %.32s…",
        "Probando %.32s…",
        "Essai de %.32s…",
        "Provo %.32s…",
        "%.32s を試行中…",
        "Testando %.32s…",
        "正在尝试 %.32s…",
    } },
    { {
        "Joined and saved %s.",
        "Conectado a %s y guardada.",
        "%s rejoint et enregistré.",
        "Collegato a %s e salvata.",
        "%s に接続して保存しました。",
        "Conectado a %s e salva.",
        "已连接并保存 %s。",
    } },
    { {
        "%s was not found. Is it in range?",
        "No se encontró %s. ¿Está al alcance?",
        "%s introuvable. Est-il à portée?",
        "%s non trovata. È nel raggio?",
        "%s が見つかりません。範囲内ですか？",
        "%s não foi encontrada. Está ao alcance?",
        "找不到 %s。是否在范围内？",
    } },
    { {
        "%s refused the password.",
        "%s rechazó la contraseña.",
        "%s a refusé le mot de passe.",
        "%s ha rifiutato la password.",
        "%s がパスワードを拒否しました。",
        "%s recusou a senha.",
        "%s 拒绝了密码。",
    } },
    { {
        "%s did not answer.",
        "%s no respondió.",
        "%s n'a pas répondu.",
        "%s non ha risposto.",
        "%s から応答がありません。",
        "%s não respondeu.",
        "%s 没有响应。",
    } },
    { {
        "Wi-Fi is off.",
        "La Wi-Fi está apagada.",
        "Le Wi-Fi est coupé.",
        "Il Wi-Fi è spento.",
        "Wi-Fiがオフです。",
        "O Wi-Fi está desligado.",
        "Wi-Fi 已关闭。",
    } },
    { {
        "That could not be started. Try again.",
        "No se pudo empezar. Inténtalo otra vez.",
        "Impossible de lancer cela. Réessayez.",
        "Non è stato possibile avviarlo. Riprova.",
        "開始できませんでした。もう一度お試しください。",
        "Não foi possível iniciar. Tente de novo.",
        "无法开始。请重试。",
    } },
    { {
        "Could not join %s.",
        "No se pudo conectar a %s.",
        "Connexion à %s impossible.",
        "Impossibile collegarsi a %s.",
        "%s に接続できませんでした。",
        "Não foi possível conectar a %s.",
        "无法连接 %s。",
    } },
    { {
        "Type the network's name, then its password.",
        "Escribe el nombre de la red y luego su contraseña.",
        "Tapez le nom du réseau, puis son mot de passe.",
        "Digita il nome della rete, poi la password.",
        "ネットワーク名、次にパスワードを入力。",
        "Digite o nome da rede e depois a senha.",
        "输入网络名称，再输入密码。",
    } },
    { {
        "Back",
        "Atrás",
        "Retour",
        "Indietro",
        "戻る",
        "Voltar",
        "返回",
    } },
    { {
        "Done",
        "Listo",
        "Terminé",
        "Fatto",
        "完了",
        "Pronto",
        "完成",
    } },
    { {
        "Join",
        "Conectar",
        "Rejoindre",
        "Collegati",
        "接続",
        "Conectar",
        "连接",
    } },
    { {
        "space",
        "espacio",
        "espace",
        "spazio",
        "スペース",
        "espaço",
        "空格",
    } },
};

const int netform_text_count = (int)(sizeof netform_text_rows / sizeof netform_text_rows[0]);

void netform_set_language(const char *code)
{
    s_lang = 0;
    if (!code) return;
    for (int i = 1; i < NETFORM_TEXT_LANGS; i++) {
        const char *l = netform_text_langs[i];
        const size_t n = strlen(l);
        /* "zh-CN" whole; the others as a language, "pt-BR" being "pt" */
        if (strncmp(code, l, n) == 0 && (code[n] == '\0' || (n == 2 && (code[n] == '-' || code[n] == '_')))) {
            s_lang = i;
            return;
        }
    }
}

const char *netform_text(const char *en)
{
    if (s_lang == 0) return en;
    for (int i = 0; i < netform_text_count; i++) {
        if (strcmp(netform_text_rows[i].s[0], en) == 0) {
            const char *t = netform_text_rows[i].s[s_lang];
            return t && t[0] ? t : en;
        }
    }
    return en;
}

