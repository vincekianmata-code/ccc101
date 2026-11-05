#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h>
    void sleep_ms(int milliseconds) {
        Sleep(milliseconds);
    }
    void enable_ansi() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            GetConsoleMode(hOut, &dwMode);
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#else
    #include <unistd.h>
    void sleep_ms(int milliseconds) {
        usleep(milliseconds * 1000);
    }
    void enable_ansi() {
    }
#endif

#define CLEAR_SCREEN "\033[2J\033[H"
#define HIDE_CURSOR  "\033[?25l"
#define SHOW_CURSOR  "\033[?25h"

#define COLOR_RESET   "\033[0m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_WHITE   "\033[1;37m"

// Renders the user's complete ASCII face with dynamic eye-blinking animation
void draw_full_ascii_face(int eye_state) {
    printf("%s", COLOR_CYAN);
    printf("                                                                .:^^^^^^:::::::::^^^^^^^:^::::::::::::^^^^^^:::::::::::::.\n");
    printf("                                                              .:^^^^^^:::::::::::::::^^::::::::::::::::::::::::::^::::::::^::.\n");
    printf("                                                           :^^^^^^^:::::.....:....::::::::::::::....:.:...::....:::::.:...::.::::::. \n");
    printf("                                                         .^~^^^:^^:::::.::::::.:.::::.::::::::::::::::..:..::..:::::::::::::::::::::^:.\n");
    printf("                                                       .^~~^^::^^:::::::::::..:::::..:.:...:^^^~^^::::......::::::..::^^:::::::^::::::::\n");
    printf("                                                      :~~^^^^:^^^::::::::::::::::::.::.::^~~!~~^:::.........:::::..:::::^^^^^^^^^^^::::^:.\n");
    printf("                                                     .^~~^:^^^^^~^^^::::::::::::::::::::^^~!~~^::..........:::::::..::::..::::^^^^^~~^^^:^^.\n");
    printf("                                                 .^^~~~^:~~^^^~~~~~^^:::^::::^^^:::::::^^^^^^^~^^^:::::::^~^^~^^:::::......::::^^^~~~!~~!!~~:\n");
    printf("                                                .~~!~~~~~~^^^^~~~~~^^^^~^^::^~~^^^^:::^^~~~~!!~~~~^^^^^^~~~~~!~^^::::........::::^^~~!77!~~~~. \n");
    printf("                                               .~!!!~~~~~~^^^^^^~~~~~~~~~~^~!!~^^^^^:::^~~!!~~~~~^^~~~~!!!!!!!!~~^^::::::::.:::::::::^~!!~~^^:\n");
    printf("                                              .!7!~^^!!!~~~^^^^^~~~^^^~~~~~~^^^^^^::::^^!!~~~!!!~~~!777!!7!!!?77!~~^^^^^^^::.::...::::::^~~~~^\n");
    printf("                                             .!?7!~~~!77!~~^~~~~~^^~^^~~~^~^^^^::::::^~~!!!!777777!!77!!7!~!7??7!~77!!!~~^^::::...::::::^^^~~~.\n");
    printf("                                            ^77!!!~~!77!!!!!!!~~^^^^~~~~~^^~^^^:::^^^^~~~!!!?????7!!7!~~~~!!7?7!!7???JJ7!^:::...:::::^^^^~~~~!^ \n");
    printf("                                           ~7777!~~!777!~^~~!~~~^^^^^^^^^^^^^^^^^^^~~^^~~~!!?JJJJJ?7?!!~~!7777!!7J?JYJ?7~^^::::..:::^~~~~~~^~!!. \n");
    printf("                                          ^777!!~~7777!!~~^^^^^^^^^^:^^^^^~!~~~~~~^!77!!~~~!?JYYJJJ?J?~^~7J777!7??????!~~^:::::::::^~~~!~^^^~!~~.\n");
    printf("                                         ^??77~~!77?7!77!~^^^^^^^^^^^^~~~7?J?77!!!~~!!7~~~~~~~!??J?7!^~!!?JJ??77777?J7!~!~^^::::::^~!!~~~^:^~!~^:.\n");
    printf("                                         !77!~^!77??77!!~^^^^^^^^^^^~!!?JYYYJ?Y?7!77!!!!~~~~~^~~~~~!!7?77?YYY?7!!!7???7!!~!~:::^::~!7!~~^^:^~~^^::.\n");
    printf("                                        .!!7~~77777777!~^^^^^^^^^^~!?JYY555YJJYYJ7!7?777!!!!!~~!!7?JY55YJ??JYJ?!!~!!777!!!!~^^~^^:^~!~^^~~^^^^:::::. \n");
    printf("                                        ^!!!!77!!!!777!~~^^^^^^^~!?Y5PPPPPPYJY5P5YJ777??777777?JJJ5GGGGGP5YYYYY?!!~!7??777!!!!7^^:^~~^^^^~~^:....:::.\n");
    printf("                                       .~!~~77~~^~~~~~~~^^~~!!!!7?5PPPPPPP5555PPPP5YJJ????JJY55PP55GGBBBBBBGGP5Y?777?JJJJ???777!^::^^^:^^^^^^::.....: \n");
    printf("                                       ^~~~~~~!!~~~~!??7!7?77?5PP5555PPPPPPPPPPPPPPPPPPPPPPPGGGGGGGGGBBBBBBBBBGP5PPP555555555Y?7?~:^~~^^^^^:........:.\n");
    printf("                                       ^~~~~~~!!~~~~!??7!7?77?5PP5555PPPPPPPPPPPPPPPPPPPPPPPGGGGGGGGGBBBBBBBBBGP5PPP555555555Y?7?~:^~~^^^^^:........:.\n");
    printf("                                       ~!77!7?7~~~~!7?!!?YY5PGGGPPPPPPPPPPPPPPPPPPPPGGGGGGGGGGGBBGGGGBBBB##BBBBGGGGGGPPPPPPPP5J!!~^^~~^^^::...:::::^.\n");
    printf("                                       !7?77!~~!!7777!7YPGBBBGGGGGGGGGPPPPGGGGGGGPGGGGGGBGGBBBBBBBBBB#########BBBBBGGGGGGGPPPPP5Y?7!^~~~~~^^:::..:::^.\n");
    printf("                                       ^~!?777???7!7?5GBBBBGPPPP5555PPPPPPPGGGGGGGGBBBBBB#################BBBGP555YYJJ?7777!!!77?JJYYY?~^^^^:::::^^^ \n");
    printf("                                       :~7777!7J?77?5GBBBGP5YYYJ?7777777?????JJYY5PGGGBBBBBB###########BBBBG5YJ??77777?77???777!!~!7JYYY7^^^^^^^^~~^:\n");
    printf("                                       .!!7777?7!~7YGBBBPYJJ??777!77!!!!!7!!!!!7?JJ55PGGGBBBBBBBBBB##BBBBGPYYYJYJJJYYY55PPPPP5YYJ?!!!7JYJ~^^~~^~~~~~.\n");
    printf("                                        ~777!77~~!?5GBGPJ????JJJJJJJJJJJ????????JYYY5PPGGGGBBGBBBBBBBBBBGGP5PPPPPGGGGBBBBBBBGGGPP5YJ?!7JY7^~~~~~~^~^\n");
    printf("                                        .7!7!77!!!JPGGPJJ55PPPPPPPPGGGGPPP55555555555PPPGGGGGGBBBBBBGBBGGGGGGGGGBBBBB####BBBBGGGGPP55YJJYJ~~~~~^^^^.\n");
    printf("                                         ^77777777JPGG55GBBBBBBBBBBBBBBBBBBGGGPPPPPPPPPGGGGGGBBBBBBBBBGGGGGGGGBBBBBBBBBBBBBBBGGGGGPPPP5YYJ!!!!~^^~^ \n");
    printf("                                         .7?777!7?JPGGGBBBB#####BBBBBBBBBBBBGGGGGGPPPPPGGGGGBBBB#BBBBBGGGGGGGGGGGGGGGBBB#BBBGGGGGGGPPP55YY7~!!~^~^\n");
    printf("                                         .!7!7!7?YGGGGBBBB##BBBBBGGGPGGGGGPPPPPPGGPPPGGGGGBBBB###BBBBBGGGGGGGP5YYJJ??JYJJJJYY55PPPPPPP55Y?!~~~~~.\n");
    
    // Dynamic Eye-Blinking Section
    if (eye_state == 0) {
        // Open Eyes State
        printf("                                          .!!!!!7JPGGGGGGGGBBBGP5YJ?777????YJJJYPGGPPGGGGBBBBBB#BBBBBGGGGBBBP5YYYJ!!!!!~~!JYJ??JJY5PPPP55J7!~~^^ \n");
        printf("                                           :!!~!!JPGBBBGGP5YJ?JY55J!~~~~!7YGGP5?JGBGGGGBBBBBBBBBBBGGGGGGG##BPBPPPPY?7777?5PP5YJJJY5PPGPP5Y7~!!77~:\n");
        printf("                                          :!?7!!!JPGB###BGP5YYYPGGPY?777?YPPPPPPPGBGGGBBBBBBBBBBBBGGGGGGGBBBBGGGPPPPPGP5PPP55PPPPPPGGGGP5Y??YPGP5Y?\n");
    } else {
        // Closed / Blinking Eyes State
        printf("                                          .!!!!!7J---GGGGGGGBBBGP5YJ?777????YJJJYPGGPPGGGGBBBBBB#BBBBB---GBBBP5YYYJ!!!!!~~!JYJ??JJY5PPPP55J7!~~^^ \n");
        printf("                                           :!!~!!JP---GGP5YJ?JY55J!~~~~!7YGGP5?JGBGGGGBBBBBBBBBBB---GGGGG##BPBPPPPY?7777?5PP5YJJJY5PPGPP5Y7~!!77~:\n");
        printf("                                          :!?7!!!JP---##BGP5YYYPGGPY?777?YPPPPPPPGBGGGBBBBBBBBBBBB---GGGBBBBGGGPPPPPGP5PPP55PPPPPPGGGGP5Y??YPGP5Y?\n");
    }

    printf("                                         .JPGBPY?7JGGB###BGGGGGPP555P55PPGGGGGGGBBGGGGGBBBBBBBBBBBBBGGGGGGGGBBBBBBBBBBBBBBBBBBBBBGGGGGGPPP5J5GGGP5Y5?\n");
    printf("                                         ^GYJYPGPYYGBBBBBBBBB####BBBBBBBBBBBBBBBBBGGBBBBBBBBBBBBBBBBBBGGGGGGGBBB##BB######BBBBBBBBBBGGGPPP5J5GGGGGP55.\n");
    printf("                                          75YJ5#G5YGGBBBBBB#####BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBGBBBBBBBBGGGGGBBB##############BBBBBBBGGGPP5Y5B#GGBGPP:\n");
    printf("                                           YPYP#G5YPGBBB########BBBBBBBBBBBBBBBBBBBBBBB#BBBGGGGGGGGGGGGBBGGGGGBB###############BBBBBBBGGPP5YPB#BGBPP5.\n");
    printf("                                           !G5P#BG5PGBB##&&&&###BBBBBBBBBBBBBBBBBBB####BBGGGGGGGGGGGGGGGBBBGGGBB###############BBBBBBBGGPP55PGBBGGPG~\n");
    printf("                                           .P5PBG5YPGBB##&&&###BBBBBBBBBBBBBBBBBBB###BBGGGGGGGGGGGGGGGGGGGGBBBBB##&###########BBBBBBBBGGGPP5PGGBBGG7\n");
    printf("                                            7PPG5YJ5GBB##&&&###BBBBBBBBBBBBBBBBBBBBBBGGGGGGGGGBBBBBGGGGGGGGGGB##############BBBBBBBBBGGGPPP5PGGGBG?\n");
    printf("                                             YGG5YY5GBB##&&#####BBBBBBBBBBBBBBBBBGGGGGGBBBBBBB####BBBBBGGGGGGG##############BBBBBBBBGGGGGPP5PPPGBY\n");
    printf("                                             :GB5YJYGBB#########BBBBBBBBBBBBBBBBPPGGBBBBBBBBBB#####BBBBBBBBBGGG########B####BBBBBBBBBGGGPPP55PGBG~\n");
    printf("                                              7BGPP5GBBB#########BBBBBBBBBB###BPPBB##BBBGGGBBBBBBBBBBBB####BBBGB############BBBBBBBBBGGGGPP55PGG5.\n");
    printf("                                              .5GGGGGBBBB########BBBBBBBBBB###G5PBBBBGP55PGGGGGGGGGGP555PGBBBBGG############BBBBBBBBGGGGGPP55GGG7\n");
    printf("                                               ~GBBGGGBBB########BBBBBBBBB###BG55PGGGP5J??YPGGPGGGGGP5JJY5PGGGGB############BBBBBBBBGGGGGPP55GBY.\n");
    printf("                                                7BBBGGBBBB#########BBBBBBB#BBBBGP55PPPGGGPPPGGGGGB#####BGPPPGGBB############BBBBBBBGGGGGGPP5PG5: \n");
    printf("                                                ~5BGGBBBBB#########BBBBBBBBBBBBBGGGGGGGGBBBB###BB###BBBBGBBBBBB##########BBBBBBGGGGGGGGGPP5Y7.\n");
    printf("                                                  :!PBBBBBB#######BBBBBBBBBBBBBBBGGGGGGGGBBB##BBBB###BBBBBBBBBBBB#######BBBBBBBBBGGGGPGGPPJ.\n");
    printf("                                                    7GBBBBBB######BBBBBBBBBBBBBBBBBBBBBBBBBB##BBBBB#BBBBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGPGPPP!\n");
    printf("                                                      JGGBBBBBB##BBBBBBBBBBBBBBBBBBBBBGGGBBBBBBBBGBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGPPPPY:\n");
    printf("                                                      :5GGGGBBBBBBBBBBBBBBBBBBBBBBBGGBBBBBBBBBGGGBB#BBBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGGPPPP57\n");
    printf("                                                       ^PGGGGBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGGBBBBBBBBBBBBBBBBBBBBBGGBBBBBBBBBBGGGGGGGGPPPPY.\n");
    printf("                                                        ^5PPGGGGGBBBBBBBBBGGGGGBBGGPPPPPPPPPPPGGGPPPPPPPPGGGGBBBBGGBBGGGGGGGGGGGGGGPPPP55^\n");
    printf("                                                         ^5PPPPGGGGGGGGGGGP55555YYYYYYY5555555PPP5555555555555PPGGGGGGGGGGGGGGGGGGPPPP55!\n");
    printf("                                                          ^Y55PPPGGGGGGPPPP55YY5PPPPPPPPP55555555555PPPP55555YYYY5YY5PGGGGGGGGGGPPP5555!\n");
    printf("                                                           :?5555PPGGGPPPPGBBBGGGB#BBBGGGGGGGGPPGGGBBBBBBGGGGPPPPGGGGGGGGGGGGGPPP5555Y~\n");
    printf("                                                             !Y5555PPPPGGGGBBBBBGGGGGBGGGGGGBBBBBB#&&#BGGPGGPGGGBBBBBGGGGGGGGP555YYY?:\n");
    printf("                                                              :?Y5555PPPPGGGGGGGGGGGGGGGGBBBBBBB##BBGGGGGGGGBBBGGGGGGGGGGPP55YYYJ!.\n");
    printf("                                                                !YY5555PPPPGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGBBBGGGGGGGGGGPP5YYYJ!.\n");
    printf("                                                                .Y5Y555PPPPPPGGGGPPPPP55PPP55PPPPPPPPGGGGGGGGGGGGGGGGGGPP55YY!.\n");
    printf("                                                                .5P5555PPPPPPPPPPPPPPPPPP55555555555PPPPGGGGGGGGGGGGGGGGPP55YYY.\n");
    printf("                                                                .YGPP555PPPPPPPPGGGGGGGGGGGGGGGGPGPGGGGGGGGGGGGGGGGGGGGPP5YY55J.\n");
    printf("                                                                 JGPPP5555PPPPPPGGGGGGGGBBBBBBBBBBBBBGGGBBBGGGGGGGGGGPP5YY5PP5J\n");
    printf("                                                                 JGPPPP55Y55PPPGGGGGGGBBBBBBBBBBBBBBBBBBBBBBBBGGGGGGPP55PGGPP5?\n");
    printf("                                                               .^YPPPPP555YY5PPPGGGGGBBBBBBBBBBBBBBBBBBBBBBBBGGGGGPP55PGGGGGPPJ\n");
    printf("                                                             .:!?Y5PPPPPPP555YY55PPPPGGGGBBBBBBBBBBBBBBBBBBBBGGGGPP55PGGBBGGGGPPY!^^^::..\n");
    printf("                                                     .:^^^^^~7?Y5PPPPPGPPPPPP5555YYY555PPPGGGGGGGGGGGGBBBBBBGGGGPP555PGBBBBBBBBGG5Y7!~~~^^^^^:.... ... . ..\n");
    printf("                                                  .^~77!~!JYPPPPPPPPPPGGPPPPPPP5555YYY5555PPPPPPGGGGGGGGGGGPPPP555PGGBBBBBBBBBBGG5Y?!~~^^^^~~~^^^^^^^^^^^^^^^^^^:::::... \n");
    printf("                                              .:^~!77777J5GGGGGGGGGGPPPGGGPPPPPPP55555YYYYYY555555555555555555PGGGBBBBBBBBBBBBBGGP5J7~~~^^^^~~^^^^^^^^^:::^^:::^:::::::::::.\n");
    printf("                                           :^~~!!!77777?5GGGGGGGGGGGGPGGGGGGGPPPPPPPP555555YYYYYYYYYYYY55PPGGGGBBBBBBBBBBBBBBBBGGP5?!~~~~^^^^~^^:::::^^^^:::::.....:::::::::::.....\n");
    printf("                                        .^~~~~~~!777777?PGBBBBBBBBBBGGGGGGGGGGGGPPPPPPPPPPPPPP55555PPPPGGGGBBBBBB##B####BBBBBBGGGPY7!^~~~~^^^~~^::::::^^^::::::.....:::::::::^^::::^^:\n");
    printf("                                     .:~~~~~~~~~!77777775GBBBBBBBBBBBGGGGGGGGBBGGGGGGGPPPPGGGGGGGGGGGGBBBBBBBB##########BBBBBBGGGP?!~^~~~~^^^^~^^:::::^^:::..::......:::::::::::::^~~~^.\n");
    printf("                             ..:::^^~!~~~~~~~~~~!7777777?PB##BB#BBBBBBGGGGGGGBBBBBBBBGGGGGGGGGBBBBBBBBBB############BBBBBBBBBBGG5?!~^~~~~~^~~~~~^^:..:^^^::::::......:::^:^::^::::^~~^^^.\n");
    printf("                     .::^~~!!~~~~~!!!~~~~~~~~~~~!!7777777YGB#######BBBBBBGBBGBGBBBBBBBBBBBBBBBBBBB################BBBBBBBBBBBGPJ7~~^^~~~~~^^^~~~^^^..:^^^::::::::.....::::::::::^^^^^^^^^::..\n");
    printf("                 .:^~~~~!!7?77!!!!~~~~~~~~~~~~~~!!7777777?5B########BBBBBBBBBBBBBBBBBBBBBBBBBBBBB########BBBBBBBBBBBBBBBBBBBPY7!~~~~~~~~^^^^^~~~~^^...:^^^::::::::.....::^^:^^^^^^^^^^^^:::^^^:. \n");
    printf("             .:^~!!!~^~~~~!77777!!!!~~~~~~~~~~~~~!!!777777?PB#########BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBG5J7!!~~~~~!~~~^^~^^~~~~^^:..:^^^:::::::::....:::^:^^^^^^^::::::^^^^^^^^.\n");
    printf("         .:^~!!!!~~^^^^^^~~~!7777!!!~~~~~~~~~~~~~!!!!777777JPB##########BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBPY?7!!!~~~~!~~~~^^^~~~~~~~^^:..:^^^^^^^^^^:.....::^^^^^^~~^:::::::::^^^^^^^:.\n");
    printf("    ::^~~~!!!!!~~^^^^^^^^~~~~!!777!!~~~~~~~~~~~~~~!!77777777JPB############BBBBBBBB######BBBBBBBBBBBBBBBBBBBBBBBBBG5J?7!!!~~!!!!!~~~~^~~~~~~~~^^^:..^^^^^^^^^^^::....::^^^^^^~^^:::::...:^^^^^^^^^.\n");
    printf("    ~~~~~!!!!!~^^^^^^^^^^~~~~~~~!7!!!~~~~~~~~~~~~~!!!!7777777JPB############################BBBBBBBBBBBBBBBBBBBBBBPY?7!!!!!!!!!!!!~~~~~^~~~~~~~~^^^:.:^^^^^^^^^^^::.....:^^^^^^^^::::::...:^^^^^^^^^^^:.\n");
    printf("    ^^~~!!!!!~~^^^^^^^^^^^~~~~~~~77!!!~~~~~~~~~~~~~!!!77777777?5B###########################BBBBBBBBBBBBBBBBBBBG5J?77!!!!!!!!!!!!~~~~~~~~~~~~~~~^~^:.^~~^^^^^^^^::::....:^^^^^^^^::::::...:^^^^^^^^^^^^^^:\n");
    printf("    ^^~!!!!!~^^^^^^^^^^^^^^~~~~^~77!!!!~~~~~~~~~~~~~!!7777777777J5GB##############################BB######BBPYJ?7!!!!!!!!!!!!!!!~~~~~~~~~~~~~~~~~~^.:^~^^^^^^^::::::....:^^^^~^^^::::::...:^^^^^^^^^^^^^^^^:\n");
    printf("    ^^~~~~~~^^^^^^^^^^^^^^^~^~~^^!7!!!!!!!!!!~~~~~~~~!!!!77777777?J5B##################################BGPYJ?77!!!!!!!!!!!!!!!~!~!~~~~~~~~~~~~~~~^..:~~~~^^^^^^^^^^^:...:^^^^^^^:::::::..::^^^^^^^^^^:^^:^^^\n");
    printf("    ^^^~~~~^^^^^^^^^^^^^~^^~^~~^^!7!!!!!!!!!!!!!!!~~~~!!!!7777777777J5G############################BBGPYJ?77!!!!!!!!!!!!!!!!~!~~!~~~~~~~~~~~~~~~^:.:^~~~~^^~^^~~^~^^:...:^^^^^~^::::::...:^^^^^^^^^::::::::^\n");
    printf("    ^^^^^^~^^^^^^^^^^~~^^~~~~~~~:~!!!!~!!!!!!!!!!!!!!~~!!!!7!!77777777?YGB############&&&&######BBGPYJ?777!!!!!!!!!!!!!!!!!!!!~~~~~~~~~~~~~~~~~~^..^^~~~~^~~~~~~^^^:....^^^^^^^^::::::...:^^^^^^^^^:::::::::\n");
    printf("    ^^^^^^^^^^^^^^^^^^^^^~~~^^~~^^!!!!~!!!!!!!!!!!!!!!!~~!!!!!!!7777777??J5PB#############BBBGP5YJ?777!!!!!!!!!!!!!!!!~~!!~~~~!~~~~~~~~~~~~~~~~^:.^~~~~~~~~~~~~~^^^.....^^^^^^^:::::::..::^^^^^^^^::::::::::\n");
    printf("    ^^^^^^^^^^^^^^^^^^^^~~~~~^^^^:!!!!~~~!!!!!!!!!!!!!!!~~~!!!!!7777777??????JY5PPPPPPP55YYJJ?77777!!!!!!!!!!!!!!!~~!!~~~~~~~~~~~~~~~~~~~~~~~~^:.:^~~~~~~~~~~~~^^^:....:^^^^^^^::.::::..:^^^^^^^^^::::::::::\n");
    printf("    ~^^^^^^^^^^^^^^^^^^^^^~^~^^^^:~!!!~~~~~!!!!!!!!!!!!!!!~~~!!!!7777777?????7777?7?777777777777!77!!!!!!!!!!!!~~~~!~~~~~~~~~~~~~~~~~~~~~~~~~~:..^~~~~~~~~^~^~^^^^:....:^^^^^^:::^^^:..:^~^^^^^^^^::::::::::\n");
    printf("    ~^^^^^^^^^^^^^^^^^^^^^^~~^^^^::!!!~~~~~~~!!!!!!!!!!!!!!!~~~!!!!!7777777777777777777777777777!!!!!!!!!!!~~~!!~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^:.^^~~~~~~~~^^^^^^^^::...:^^^^^^^^^^^^:..^^~^^^:^^^^::::::.:::\n");
    printf("%s", COLOR_RESET);
}

// Function to print fireworks celebration frames
void draw_fireworks(int frame) {
    printf("\n");
    if (frame % 2 == 0) {
        printf("%s    *   .  *      .  *   .   *\n%s", COLOR_RED, COLOR_RESET);
        printf("%s  *   \\\\  |  /  *    *  \\\\ | /  *\n%s", COLOR_YELLOW, COLOR_RESET);
        printf("%s .  - * NEW * -   . - *YEAR*-  .\n%s", COLOR_MAGENTA, COLOR_RESET);
        printf("%s  *   /  |  \\\\  *    *  / | \\\\  *\n%s", COLOR_GREEN, COLOR_RESET);
        printf("%s    *   .  *      .  *   .   *\n%s", COLOR_CYAN, COLOR_RESET);
    } else {
        printf("%s  .   *   .   *     .   *   .   *\n%s", COLOR_YELLOW, COLOR_RESET);
        printf("%s    *  \\\\ | /  *       * \\\\ | / *\n%s", COLOR_MAGENTA, COLOR_RESET);
        printf("%s  . - * 2027 * -   . - * !!!! *- .\n%s", COLOR_GREEN, COLOR_RESET);
        printf("%s    *  / | \\\\  *       * / | \\\\ *\n%s", COLOR_RED, COLOR_RESET);
        printf("%s  .   *   .   *     .   *   .   *\n%s", COLOR_WHITE, COLOR_RESET);
    }
}

int main() {
    enable_ansi();
    printf("%s", HIDE_CURSOR);

    // STEP 1: Countdown Phase (Face blinks during countdown)
    for (int count = 5; count > 0; count--) {
        printf("%s", CLEAR_SCREEN);
        int is_blinking = (count % 2 == 0) ? 1 : 0;
        draw_full_ascii_face(is_blinking);
        printf("\n%s   [ COUNTDOWN TO NEW YEAR: %s%d%s ]\n%s", COLOR_WHITE, COLOR_RED, count, COLOR_WHITE, COLOR_RESET);
        sleep_ms(800);
    }

    // STEP 2: Celebration Animation Phase (Fireworks and face blinking)
    for (int frame = 0; frame < 30; frame++) {
        printf("%s", CLEAR_SCREEN);
        int is_blinking = (frame % 3 == 0) ? 1 : 0;
        draw_full_ascii_face(is_blinking);
        draw_fireworks(frame);
        printf("\n%s    !!! HAPPY NEW YEAR 2027 !!!\n%s", COLOR_GREEN, COLOR_RESET);
        sleep_ms(250);
    }

    printf("%s", SHOW_CURSOR);
    printf("\nAnimation Finished! Press Enter to exit.\n");
    getchar();

    return 0;
}