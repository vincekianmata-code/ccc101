/*
 * ============================================================================
 *  HAPPY NEW YEAR COUNTDOWN + RUNNING MARQUEE & BLINKING ASCII PORTRAIT IN C
 * ============================================================================
 *  Features:
 *   - Dramatic 3... 2... 1... ASCII-art New Year countdown sequence before
 *     the main celebration launches!
 *   - Your custom ASCII portrait smoothly alternates between bright YELLOW and
 *     bright WHITE like a rhythmic celebratory blink!
 *   - Smooth, continuous scrolling "HAPPY NEW YEAR 2026!" marquee ticker
 *     running across the sky banner using modular loop indexing.
 *   - Multi-loop particle fireworks engine launching & bursting into radial
 *     starbursts with gravity physics and twinkling stars.
 *   - Runs continuously until you press Ctrl+C!
 *
 *  Compile & Run:
 *   gcc new_year_animation-v5.c -o new_year_animation
 *   ./new_year_animation
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#define NUM_PORTRAIT_LINES 45
#define SKY_HEIGHT 10
#define SKY_WIDTH  120
#define MAX_ROCKETS 5
#define PARTICLES_PER_ROCKET 24

/* ANSI Color Codes */
#define CLR_RESET   "\033[0m"
#define CLR_RED     "\033[1;31m"
#define CLR_GREEN   "\033[1;32m"
#define CLR_YELLOW  "\033[1;33m"
#define CLR_CYAN    "\033[1;36m"
#define CLR_MAGENTA "\033[1;35m"
#define CLR_WHITE   "\033[1;37m"

/* User's Custom ASCII Portrait (100% Intact & Unmodified) */
const char *BASE_PORTRAIT[NUM_PORTRAIT_LINES] = {
    "                                        .:^^^^^^:::::::::^^^^^^^:^::::::::::::^^^^^^:::::::::::::.",
    "                                 :^^^^^^^:::::.....:....::::::::::::::....:.:...::....:::::.:...::.::::::.",
    "                             .^~~^^::^^:::::::::::..:::::..:.:...:^^^~^^::::......::::::..::^^:::::::^::::::::",
    "                          .^~~^:^^^^^~^^^::::::::::::::::::::^^~!~~^::..........:::::::..::::..::::^^^^^~~^^^:^^.",
    "                      .~~!~~~~~~^^^^~~~~~^^^^~^^::^~~^^^^:::^^~~~~!!~~~~^^^^^^~~~~~!~^^::::........::::^^~~!77!~~~~.",
    "                    .!7!~^^!!!~~~^^^^^~~~^^^~~~~~~^^^^^^::::^^!!~~~!!!~~~!777!!7!!!?77!~~^^^^^^^::.::...::::::^~~~~^",
    "                  ^77!!!~~!77!!!!!!!~~^^^^~~~~~^^~^^^:::^^^^~~~!!!?????7!!7!~~~~!!7?7!!7???JJ7!^:::...:::::^^^^~~~~!^",
    "                ^777!!~~7777!!~~^^^^^^^^^^:^^^^^~!~~~~~~^!77!!~~~!?JYYJJJ?J?~^~7J777!7??????!~~^:::::::::^~~~!~^^^~!~~.",
    "               !77!~^!77??77!!~^^^^^^^^^^^~!!?JYYYJ?Y?7!77!!!!~~~~~^~~~~~!!7?77?YYY?7!!!7???7!!~!~:::^::~!7!~~^^:^~~^^::",
    "              ^!!!!77!!!!777!~~^^^^^^^~!?Y5PPPPPPYJY5P5YJ777??777777?JJJ5GGGGGP5YYYYY?!!~!7??777!!!!7^^:^~~^^^^~~^:....:",
    "             ^~~~~~~!!~~~~!??7!7?77?5PP5555PPPPPPPPPPPPPPPPPPPPPPPGGGGGGGGGBBBBBBBBBGP5PPP555555555Y?7?~:^~~^^^^^:......",
    "             ~!77!7?7~~~~!7?!!?YY5PGGGPPPPPPPPPPPPPPPPPPPPGGGGGGGGGGGBBGGGGBBBB##BBBBGGGGGGPPPPPPPPP5J!!~^^~~^^^::...:::",
    "             ^~!?777???7!7?5GBBBBGPPPP55555PPPPPPPGGGGGGGGBBBBBB#################BBBGP555YYJJ?7777!!!77?JJYYY?~^^^^:::::",
    "             .!!7777?7!~7YGBBBPYJJ??777!77!!!!!7!!!!!7?JJ55PGGGBBBBBBBBBB##BBBBGPYYYJYJJJYYY55PPPPP5YYJ?!!!7JYJ~^^~~^~~~",
    "              .7!7!77!!!JPGGPJJ55PPPPPPPPGGGGPPP55555555555PPPGGGGGGBBBBBBGBBGGGGGGGGGBBBBB####BBBBGGGGPP55YJJYJ~~~~~^^^",
    "               .7?777!7?JPGGGBBBB#####BBBBBBBBBBBBGGGGGGPPPPPGGGGGBBBB#BBBBBGGGGGGGGGGGGGGGBBB#BBBGGGGGGGPPP55YY7~!!~^~^",
    "                 .!!!!!7JPGGGGGGGGBBBGP5YJ?777????YJJJYPGGPPGGGGBBBBBB#BBBBBGGGGBBBP5YYYJ!!!!!~~!JYJ??JJY5PPPP55J7!~~^^",
    "                 :!?7!!!JPGB###BGP5YYYPGGPY?777?YPPPPPPPGBGGGBBBBBBBBBBBBGGGGGGGBBBBGGGPPPPPGP5PPP55PPPPPPGGGGP5Y??YPGP5",
    "               ^GYJYPGPYYGBBBBBBBBB####BBBBBBBBBBBBBBBBBGGBBBBBBBBBBBBBBBBBBGGGGGGGBBB##BB######BBBBBBBBBBGGGPPP5J5GGGGG",
    "                 YPYP#G5YPGBBB########BBBBBBBBBBBBBBBBBBBBBBB#BBBGGGGGGGGGGGGBBGGGGGBB###############BBBBBBBGGPP5YPB#BGB",
    "                 .P5PBG5YPGBB##&&&###BBBBBBBBBBBBBBBBBBB###BBGGGGGGGGGGGGGGGGGGGGBBBBB##&###########BBBBBBBBGGGPP5PGGBBG",
    "                   YGG5YY5GBB##&&#####BBBBBBBBBBBBBBBBBGGGGGGBBBBBBB####BBBBBGGGGGGG##############BBBBBBBBGGGGGPP5PPPGBY",
    "                    7BGPP5GBBB#########BBBBBBBBBB###BPPBB##BBBGGGBBBBBBBBBBBB####BBBGB############BBBBBBBBBGGGGPP55PGG5.",
    "                     ~GBBGGGBBB########BBBBBBBBB###BG55PGGGP5J??YPGGPGGGGGP5JJY5PGGGGB############BBBBBBBBGGGGGPP55GBY.",
    "                       ~5BGGBBBBB#########BBBBBBBBBBBBBGGGGGGGGBBBB###BB###BBBBGBBBBBB##########BBBBBBGGGGGGGGGPP5Y7.",
    "                           7GBBBBBB######BBBBBBBBBBBBBBBBBBBBBBBBBB##BBBBB#BBBBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGPGPPP!",
    "                            :5GGGGBBBBBBBBBBBBBBBBBBBBBBBGGBBBBBBBBBGGGBB#BBBBBBBBBBBBBBBBBBBBBBBBBBBGGGGGGPPPP57",
    "                              ^5PPGGGGGBBBBBBBBBGGGGGBBGGPPPPPPPPPPPGGGPPPPPPPPGGGGBBBBGGBBGGGGGGGGGGGGGGPPPP55^",
    "                                ^Y55PPPGGGGGGPPPP55YY5PPPPPPPPP55555555555PPPP55555YYYY5YY5PGGGGGGGGGGPPP5555!",
    "                                   !Y5555PPPPGGGGBBBBBGGGGGBGGGGGGBBBBBB#&&#BGGPGGPGGGBBBBBGGGGGGGGP555YYY?:",
    "                                      !YY5555PPPPGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGBBBGGGGGGGGGGPP5YYYJ!.",
    "                                      .5P5555PPPPPPPPPPPPPPPPPP55555555555PPPPGGGGGGGGGGGGGGGGPP55YYY.",
    "                                       JGPPP5555PPPPPPGGGGGGGGBBBBBBBBBBBBBGGGBBBGGGGGGGGGGPP5YY5PP5J",
    "                                     .^YPPPPP555YY5PPPGGGGGBBBBBBBBBBBBBBBBBBBBBBBBGGGGGPP55PGGGGGPPJ",
    "                       .:^^^^^~7?Y5PPPPPGPPPPPP5555YYY555PPPGGGGGGGGGGGGBBBBBBGGGGPP555PGBBBBBBBBGG5Y7!~~~^^^^^:.... ...",
    "                .:^~!77777J5GGGGGGGGGGPPPGGGPPPPPPP55555YYYYYY555555555555555555PGGGBBBBBBBBBBBBBGGP5J7~~~^^^^~~^^^^^^^^",
    "          .^~~~~~~!777777?PGBBBBBBBBBBGGGGGGGGGGGGPPPPPPPPPPPPPP55555PPPPGGGGBBBBBB##B####BBBBBBGGGPY7!^~~~~^^^~~^::::::",
    ".:::^^~!~~~~~~~~~~!7777777?PB##BB#BBBBBBGGGGGGGBBBBBBBBGGGGGGGGGBBBBBBBBBB############BBBBBBBBBBGG5?!~^~~~~~^~~~~~^^:..:",
    "!!!!~~~~~~~~~~~~~~!!7777777?5B########BBBBBBBBBBBBBBBBBBBBBBBBBBBBB########BBBBBBBBBBBBBBBBBBBPY7!~~~~~~~~^^^^^~~~~^^...",
    "777!!!~~~~~~~~~~~~~!!!!777777JPB##########BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBPY?7!!!~~~~!~~~~^^^~~~~~~~^^:..",
    "~~!7!!!~~~~~~~~~~~~~!!!!7777777JPB############################BBBBBBBBBBBBBBBBBBBBBBPY?7!!!!!!!!!!!!~~~~~^~~~~~~~~^^^:.:",
    "~^~77!!!!~~~~~~~~~~~~~!!7777777777J5GB##############################BB######BBPYJ?7!!!!!!!!!!!!!!!~~~~~~~~~~~~~~~~~~^.:^",
    "~^^!7!!!!!!!!!!!!!!!~~~~!!!!7777777777J5G############################BBGPYJ?7!!!!!!!!!!!!!!!~!~~!~~~~~~~~~~~~~~~^:.:^~~~",
    "~~^^!!!!~!!!!!!!!!!!!!!!!~~!!!!!!!7777777??J5PB#############BBBGP5YJ?777!!!!!!!!!!!!!!!!~~!!~~~~!~~~~~~~~~~~~~~~~^:.^~~~",
    "^^^:~!!!~~~~~!!!!!!!!!!!!!!!~~~!!!!7777777?????7777?7?777777777777!77!!!!!!!!!!!!~~~~!~~~~~~~~~~~~~~~~~~~~~~~~~~:..^~~~~"
};

/* Big Block ASCII Digits for the 3 - 2 - 1 Countdown */
const char *COUNTDOWN_DIGITS[3][7] = {
    /* Number 3 */
    {
        "  .d8888b.  ",
        " d88P  Y88b ",
        "      .d88P ",
        "     8888\"  ",
        "      \"Y8b. ",
        " 888    888 ",
        "  Y888888P  "
    },
    /* Number 2 */
    {
        "  .d8888b.  ",
        " d88P  Y88b ",
        "        888 ",
        "      .d88P ",
        "  .od888P\"  ",
        " d88P\"      ",
        " 888888888  "
    },
    /* Number 1 */
    {
        "    d888    ",
        "   d8888    ",
        "     888    ",
        "     888    ",
        "     888    ",
        "     888    ",
        "   8888888  "
    }
};

typedef struct {
    float x, y;
    float vx, vy;
    int active;
    int life;
    char symbol;
    const char *color;
} Particle;

typedef struct {
    int x, y;
    int target_y;
    int exploded;
    int active;
    const char *color;
    Particle sparks[PARTICLES_PER_ROCKET];
} Firework;

/* 24-Point Radial Starburst Direction Vectors */
const float DX[PARTICLES_PER_ROCKET] = {
     0.0f,  0.5f,  1.0f,  1.4f,  1.7f,  1.9f,  2.0f,  1.9f,
     1.7f,  1.4f,  1.0f,  0.5f,  0.0f, -0.5f, -1.0f, -1.4f,
    -1.7f, -1.9f, -2.0f, -1.9f, -1.7f, -1.4f, -1.0f, -0.5f
};

const float DY[PARTICLES_PER_ROCKET] = {
    -1.0f, -0.96f, -0.86f, -0.71f, -0.5f, -0.26f,  0.0f,  0.26f,
     0.5f,  0.71f,  0.86f,  0.96f,  1.0f,  0.96f,  0.86f,  0.71f,
     0.5f,  0.26f,  0.0f, -0.26f, -0.5f, -0.71f, -0.86f, -0.96f
};

const char *FIREWORK_COLORS[] = {
    CLR_RED, CLR_GREEN, CLR_YELLOW, CLR_CYAN, CLR_MAGENTA, CLR_WHITE
};

void init_terminal(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0004; /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
    printf("\033[2J\033[?25l");
    fflush(stdout);
}

/* Fun Pre-Show New Year Eve Countdown (3... 2... 1... HAPPY NEW YEAR!) */
void run_countdown(void) {
    int step, pulse, r, c;
    const char *step_colors[3] = {CLR_CYAN, CLR_YELLOW, CLR_RED};
    const char *subtitles[3] = {
        "GET READY TO CELEBRATE...",
        "ALMOST MIDNIGHT...",
        "HERE WE GO!!!"
    };

    for (step = 0; step < 3; step++) {
        for (pulse = 0; pulse < 10; pulse++) {
            printf("\033[H");
            const char *digit_clr = (pulse % 2 == 0) ? step_colors[step] : CLR_WHITE;

            /* Top padding with twinkling stars */
            for (r = 0; r < 8; r++) {
                for (c = 0; c < SKY_WIDTH; c++) {
                    if (((r * 31 + c * 17 + pulse) % 73) == 0) {
                        printf(CLR_YELLOW "*" CLR_RESET);
                    } else if (((r * 19 + c * 23 - pulse) % 97) == 0) {
                        printf(CLR_CYAN "." CLR_RESET);
                    } else {
                        putchar(' ');
                    }
                }
                printf("\033[K\n");
            }

            /* Header box */
            printf(CLR_YELLOW "%*s+--------------------------------------------------+" CLR_RESET "\033[K\n",
                   (SKY_WIDTH - 52) / 2, "");
            printf(CLR_YELLOW "%*s|" CLR_WHITE "         NEW YEAR'S EVE COUNTDOWN 2026            " CLR_YELLOW "|" CLR_RESET "\033[K\n",
                   (SKY_WIDTH - 52) / 2, "");
            printf(CLR_YELLOW "%*s+--------------------------------------------------+" CLR_RESET "\033[K\n\n",
                   (SKY_WIDTH - 52) / 2, "");

            /* Big ASCII Number */
            for (r = 0; r < 7; r++) {
                printf("%*s%s%s" CLR_RESET "\033[K\n",
                       (SKY_WIDTH - 12) / 2, "",
                       digit_clr,
                       COUNTDOWN_DIGITS[step][r]);
            }

            printf("\n");
            int sub_len = (int)strlen(subtitles[step]);
            printf("%*s" CLR_GREEN "%s" CLR_RESET "\033[K\n",
                   (SKY_WIDTH - sub_len) / 2, "",
                   subtitles[step]);

            /* Clear remaining screen lines cleanly */
            for (r = 0; r < 34; r++) {
                printf("\033[K\n");
            }

            fflush(stdout);
            SLEEP_MS(95);
        }
    }

    /* Quick "MIDNIGHT! HAPPY NEW YEAR!" flash before main animation */
    for (pulse = 0; pulse < 8; pulse++) {
        printf("\033[H");
        const char *flash_clr = (pulse % 2 == 0) ? CLR_YELLOW : CLR_MAGENTA;
        for (r = 0; r < 11; r++) {
            printf("\033[K\n");
        }
        printf("%*s%s************************************************************" CLR_RESET "\033[K\n",
               (SKY_WIDTH - 60) / 2, "", flash_clr);
        printf("%*s%s*       M I D N I G H T !   H A P P Y   N E W   Y E A R !  *" CLR_RESET "\033[K\n",
               (SKY_WIDTH - 60) / 2, "", CLR_WHITE);
        printf("%*s%s************************************************************" CLR_RESET "\033[K\n",
               (SKY_WIDTH - 60) / 2, "", flash_clr);
        for (r = 0; r < 40; r++) {
            printf("\033[K\n");
        }
        fflush(stdout);
        SLEEP_MS(85);
    }
}

void launch_firework(Firework *fw) {
    fw->x = 12 + rand() % (SKY_WIDTH - 24);
    fw->y = SKY_HEIGHT - 1;
    fw->target_y = 1 + rand() % 4;
    fw->exploded = 0;
    fw->active = 1;
    fw->color = FIREWORK_COLORS[rand() % 6];
}

void update_fireworks(Firework fireworks[], int count) {
    int i, j;
    const char spark_chars[] = {'*', '+', 'o', '.', '@', '#'};

    for (i = 0; i < count; i++) {
        if (!fireworks[i].active) {
            if (rand() % 10 < 4) {
                launch_firework(&fireworks[i]);
            }
            continue;
        }

        if (!fireworks[i].exploded) {
            fireworks[i].y--;
            if (fireworks[i].y <= fireworks[i].target_y) {
                fireworks[i].exploded = 1;
                for (j = 0; j < PARTICLES_PER_ROCKET; j++) {
                    fireworks[i].sparks[j].x = (float)fireworks[i].x;
                    fireworks[i].sparks[j].y = (float)fireworks[i].y;
                    fireworks[i].sparks[j].vx = DX[j] * (0.7f + (rand() % 5) * 0.14f);
                    fireworks[i].sparks[j].vy = DY[j] * (0.5f + (rand() % 4) * 0.10f);
                    fireworks[i].sparks[j].active = 1;
                    fireworks[i].sparks[j].life = 5 + rand() % 5;
                    fireworks[i].sparks[j].symbol = spark_chars[rand() % 6];
                    fireworks[i].sparks[j].color = fireworks[i].color;
                }
            }
        } else {
            int any_alive = 0;
            for (j = 0; j < PARTICLES_PER_ROCKET; j++) {
                if (fireworks[i].sparks[j].active) {
                    fireworks[i].sparks[j].x += fireworks[i].sparks[j].vx;
                    fireworks[i].sparks[j].y += fireworks[i].sparks[j].vy;
                    fireworks[i].sparks[j].vy += 0.08f;
                    fireworks[i].sparks[j].life--;
                    if (fireworks[i].sparks[j].life <= 0) {
                        fireworks[i].sparks[j].active = 0;
                    } else {
                        any_alive = 1;
                    }
                }
            }
            if (!any_alive) {
                fireworks[i].active = 0;
            }
        }
    }
}

void render_sky_and_running_banner(int frame, Firework fireworks[], int count) {
    char canvas[SKY_HEIGHT][SKY_WIDTH + 1];
    const char *color_map[SKY_HEIGHT][SKY_WIDTH];
    int r, c, i, j;

    /* Clear sky buffer & render twinkling stars */
    for (r = 0; r < SKY_HEIGHT; r++) {
        for (c = 0; c < SKY_WIDTH; c++) {
            canvas[r][c] = ' ';
            color_map[r][c] = CLR_WHITE;
            if (((r * 37 + c * 13 + frame) % 89) == 0) {
                canvas[r][c] = '.';
                color_map[r][c] = CLR_CYAN;
            } else if (((r * 19 + c * 29 - frame) % 127) == 0) {
                canvas[r][c] = '+';
                color_map[r][c] = CLR_YELLOW;
            }
        }
        canvas[r][SKY_WIDTH] = '\0';
    }

    /* Plot firework rockets and starburst sparks */
    for (i = 0; i < count; i++) {
        if (!fireworks[i].active) continue;

        if (!fireworks[i].exploded) {
            int rx = fireworks[i].x;
            int ry = fireworks[i].y;
            if (ry >= 0 && ry < SKY_HEIGHT && rx >= 0 && rx < SKY_WIDTH) {
                canvas[ry][rx] = '|';
                color_map[ry][rx] = fireworks[i].color;
                if (ry + 1 < SKY_HEIGHT) {
                    canvas[ry + 1][rx] = ':';
                    color_map[ry + 1][rx] = CLR_YELLOW;
                }
            }
        } else {
            for (j = 0; j < PARTICLES_PER_ROCKET; j++) {
                if (fireworks[i].sparks[j].active) {
                    int sx = (int)(fireworks[i].sparks[j].x + 0.5f);
                    int sy = (int)(fireworks[i].sparks[j].y + 0.5f);
                    if (sy >= 0 && sy < SKY_HEIGHT && sx >= 0 && sx < SKY_WIDTH) {
                        canvas[sy][sx] = fireworks[i].sparks[j].symbol;
                        color_map[sy][sx] = fireworks[i].sparks[j].color;
                    }
                }
            }
        }
    }

    /*
     * Running "HAPPY NEW YEAR" Marquee Ticker!
     * Scrolls smoothly across the banner window on every single frame.
     */
    const char *marquee_text =
        "  ***  H A P P Y   N E W   Y E A R   2 0 2 6  ! ! !  "
        "  * . +  W I S H I N G   Y O U   J O Y ,   P E A C E   &   S U C C E S S  + . *  ";
    int msg_len = (int)strlen(marquee_text);
    int box_width = 76;
    int start_col = (SKY_WIDTH - box_width) / 2;
    const char *banner_clr = FIREWORK_COLORS[(frame / 4) % 6];

    for (c = 0; c < box_width; c++) {
        /* Animated marquee border */
        char border_char = ((c + frame) % 4 == 0) ? '*' : '=';
        canvas[3][start_col + c] = border_char;
        color_map[3][start_col + c] = CLR_YELLOW;

        /* Scrolling message text */
        if (c == 0 || c == box_width - 1) {
            canvas[4][start_col + c] = '|';
            color_map[4][start_col + c] = CLR_YELLOW;
        } else {
            int text_idx = (c + frame) % msg_len;
            canvas[4][start_col + c] = marquee_text[text_idx];
            color_map[4][start_col + c] = banner_clr;
        }

        canvas[5][start_col + c] = border_char;
        color_map[5][start_col + c] = CLR_YELLOW;
    }

    /* Render sky buffer to console */
    for (r = 0; r < SKY_HEIGHT; r++) {
        const char *curr_clr = "";
        for (c = 0; c < SKY_WIDTH; c++) {
            if (strcmp(curr_clr, color_map[r][c]) != 0) {
                curr_clr = color_map[r][c];
                printf("%s", curr_clr);
            }
            putchar(canvas[r][c]);
        }
        printf(CLR_RESET "\033[K\n");
    }
}

/* Renders your custom ASCII portrait switching smoothly between Yellow and White */
void render_portrait(int frame) {
    char line_buf[SKY_WIDTH + 1];
    int row, col;

    /* Alternate portrait color between bright Yellow and bright White like a smooth blink */
    const char *portrait_clr = ((frame / 4) % 2 == 0) ? CLR_YELLOW : CLR_WHITE;

    for (row = 0; row < NUM_PORTRAIT_LINES; row++) {
        int orig_len = (int)strlen(BASE_PORTRAIT[row]);
        for (col = 0; col < SKY_WIDTH; col++) {
            line_buf[col] = (col < orig_len) ? BASE_PORTRAIT[row][col] : ' ';
        }
        line_buf[SKY_WIDTH] = '\0';

        /* Gentle falling New Year sparkles in empty outer margins only */
        if (row < 35) {
            int left_spark_col = (row * 3 + frame) % 11;
            int right_spark_col = SKY_WIDTH - 1 - ((row * 5 + frame) % 11);
            if (line_buf[left_spark_col] == ' ' && ((row + frame) % 4 == 0)) {
                line_buf[left_spark_col] = ((row + frame) % 8 == 0) ? '*' : '.';
            }
            if (line_buf[right_spark_col] == ' ' && ((row + frame) % 4 == 2)) {
                line_buf[right_spark_col] = ((row + frame) % 8 == 2) ? '+' : '.';
            }
        }

        printf("%s%s" CLR_RESET "\033[K\n", portrait_clr, line_buf);
    }
}

int main(void) {
    Firework fireworks[MAX_ROCKETS];
    int i;
    int frame = 0;

    srand((unsigned int)time(NULL));

    for (i = 0; i < MAX_ROCKETS; i++) {
        fireworks[i].active = 0;
    }

    init_terminal();

    /* Step 1: Run the 3... 2... 1... Midnight Countdown! */
    run_countdown();

    /* Step 2: Continuous Running Animation Loop (Press Ctrl+C to exit) */
    while (1) {
        printf("\033[H");
        update_fireworks(fireworks, MAX_ROCKETS);
        render_sky_and_running_banner(frame, fireworks, MAX_ROCKETS);
        render_portrait(frame);

        fflush(stdout);
        SLEEP_MS(85);
        frame++;
    }

    return 0;
}