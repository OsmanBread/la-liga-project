/* by yosrii
 * teams.c - صفحة الفرق ولاعبين الفريق
 * الجزء #3
 *
 * خوارزميات الداتا ستراكشر المستخدمة:
 *   - Linear Search : في getTeamById (البحث عن فريق برقمه)
 *   - Bubble Sort   : في sortPlayersByNumber (ترتيب اللاعبين
 *                     برقم القميص قبل عرضهم)
 */
#include <stdio.h>
#include <string.h>
#include "teams.h"
#include "players.h"   /* عشان deletePlayer بتاعة الجزء #4 */

/* ---------------- صفحة الفرق ---------------- */

/*
 * getTeamById
 * بتلف على قائمة الفرق وبترجع الفريق المطلوب برقمه.
 * لو الرقم مش موجود بترجع NULL.
 *
 * الخوارزمية المستخدمة: Linear Search (البحث الخطي)
 * بنعدي على الفرق واحد واحد لحد ما نلاقي الرقم المطلوب.
 *
 * (دي من الدوال المهمة في المشروع: أي دالة محتاجة فريق
 *  بتناديها ومش بتكتب لفة البحث تاني)
 */
Team *getTeamById(int teamId)
{
    for (int i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            return &teams.items[i];
        }
    }
    return NULL;
}

/*
 * addTeam
 * بتضيف فريق جديد لقائمة teams بعد ما تتأكد إن الاسم مش مكرر.
 * بترجع مؤشر للفريق الجديد، أو NULL لو الاسم مكرر
 * أو القائمة مليانة.
 */
Team *addTeam(const char *name, const char *city, const char *stadium)
{
    if (teams.count >= MAX_TEAMS) {
        return NULL;   /* القائمة مليانة */
    }

    /* التأكد إن الاسم مش مكرر */
    for (int i = 0; i < teams.count; i++) {
        if (strcmp(teams.items[i].name, name) == 0) {
            return NULL;   /* الاسم موجود قبل كده */
        }
    }

    Team *newTeam = &teams.items[teams.count];
    newTeam->id = generateId(L_TEAMS);
    strncpy(newTeam->name, name, MAX_NAME - 1);
    newTeam->name[MAX_NAME - 1] = '\0';
    strncpy(newTeam->city, city, MAX_NAME - 1);
    newTeam->city[MAX_NAME - 1] = '\0';
    strncpy(newTeam->stadium, stadium, MAX_NAME - 1);
    newTeam->stadium[MAX_NAME - 1] = '\0';

    teams.count++;
    return newTeam;
}

/*
 * getAllTeams
 * بتملأ المصفوفة اللي بتتبعتلها بكل الفرق وبترجع عددهم.
 * (المصفوفة لازم حجمها يكفي، يعني MAX_TEAMS)
 */
int getAllTeams(Team result[])
{
    for (int i = 0; i < teams.count; i++) {
        result[i] = teams.items[i];
    }
    return teams.count;
}

/*
 * printTeams
 * بتعرض كل الفرق الموجودة: الرقم، الاسم، المدينة، الملعب.
 */
void printTeams(void)
{
    if (teams.count == 0) {
        printf("No teams yet.\n");
        return;
    }

    printf("%-5s %-25s %-20s %-25s\n", "ID", "Team", "City", "Stadium");
    printf("---------------------------------------------------------------------------\n");
    for (int i = 0; i < teams.count; i++) {
        printf("%-5d %-25s %-20s %-25s\n",
               teams.items[i].id, teams.items[i].name,
               teams.items[i].city, teams.items[i].stadium);
    }
}

/* ---------------- لاعبين الفريق ---------------- */

/*
 * getPlayersByTeam
 * بتجيب لاعبين فريق معين بس من قائمة players العامة:
 * بتملأ المصفوفة اللي بتتبعتلها بلاعبين الفريق
 * وبترجع عددهم.
 * (المصفوفة لازم حجمها يكفي، يعني MAX_PLAYERS)
 */
int getPlayersByTeam(int teamId, Player result[])
{
    int count = 0;
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId) {
            result[count] = players.items[i];
            count++;
        }
    }
    return count;
}

/*
 * countTeamPlayers
 * بترجع عدد لاعبين فريق معين.
 * لو الفريق مش موجود أو مفيهوش لاعبين، بترجع 0.
 */
int countTeamPlayers(int teamId)
{
    int count = 0;
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId) {
            count++;
        }
    }
    return count;
}

/*
 * deleteTeam (اختياري)
 * بتحذف فريق من القائمة برقمه، ولاعبينه بيتحذفوا معاه.
 * بترجع true لو اتحذف، و false لو الرقم مش موجود.
 *
 * ترتيب الحذف: اللاعبين الأول (بدالة deletePlayer
 * بتاعة الجزء #4) وبعدين الفريق نفسه، عشان مفيش لاعب
 * يفضل من غير فريق.
 */
bool deleteTeam(int teamId)
{
    if (getTeamById(teamId) == NULL) {
        return false;   /* الفريق مش موجود */
    }

    /* حذف لاعبين الفريق الأول */
    Player teamPlayers[MAX_PLAYERS];
    int n = getPlayersByTeam(teamId, teamPlayers);
    for (int i = 0; i < n; i++) {
        deletePlayer(teamPlayers[i].id);
    }

    /* حذف الفريق نفسه بالتزحيف */
    for (int i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            for (int j = i; j < teams.count - 1; j++) {
                teams.items[j] = teams.items[j + 1];
            }
            teams.count--;
            return true;
        }
    }
    return false;
}

/*
 * positionName
 * بتحول مركز اللاعب (enum) لنص يتعرض على الشاشة.
 */
const char *positionName(Position position)
{
    static const char *names[] = { "GK", "DF", "MF", "FW" };
    if (position < GK || position > FW) {
        return "?";
    }
    return names[position];
}

/*
 * sortPlayersByNumber
 * بترتب اللاعبين تصاعدي حسب رقم القميص.
 *
 * الخوارزمية المستخدمة: Bubble Sort (الترتيب الفقاعي)
 * فكرتها بسيطة: بنلف على المصفوفة ونقارن كل لاعبين
 * جنب بعض، ولو ترتيبهم غلط بنبدلهم. كل لفة كاملة
 * بتطلع أكبر رقم قميص لآخر المصفوفة (زي الفقاعة
 * ما بتطلع لفوق)، وبنكرر لحد ما الكل يبقى مترتب.
 */
void sortPlayersByNumber(Player arr[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (arr[j].number > arr[j + 1].number) {
                /* تبديل اللاعبين اللي جنب بعض */
                Player temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/*
 * printTeamPlayers
 * بتعرض لاعبين فريق معين: الرقم، الاسم، رقم القميص، المركز.
 * اللاعبين بيترتبوا برقم القميص قبل العرض (Bubble Sort).
 * لو رقم الفريق مش موجود، بتطبع رسالة وبترجع من غير ما
 * البرنامج يقع (حسب قواعد الفريق).
 */
void printTeamPlayers(int teamId)
{
    Team *team = getTeamById(teamId);
    if (team == NULL) {
        printf("Team not found.\n");
        return;
    }

    printf("Players of %s:\n", team->name);

    Player result[MAX_PLAYERS];
    int count = getPlayersByTeam(teamId, result);

    if (count == 0) {
        printf("No players in this team yet.\n");
        return;
    }

    /* ترتيب اللاعبين برقم القميص قبل العرض */
    sortPlayersByNumber(result, count);

    printf("%-5s %-25s %-8s %-15s\n", "ID", "Name", "Number", "Position");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-25s %-8d %-15s\n",
               result[i].id, result[i].name, result[i].number,
               positionName(result[i].position));
    }
    printf("Total: %d player(s)\n", count);
}
