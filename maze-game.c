#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>

#define MAX_H 25
#define MAX_W 51
#define START_H 15
#define START_W 21

#define MAX_LEVELS 100
#define RECORD_FILE "records.txt"

long long best_time[MAX_LEVELS + 1];
long long best_steps[MAX_LEVELS + 1];

char maze[MAX_H][MAX_W];

int rows = START_H;
int cols = START_W;

int player_x = 1;
int player_y = 1;

int exit_x, exit_y;

int hint[MAX_H][MAX_W];
int show_hint = 0;

void set_size_for_level(int level) {
    rows = START_H + 2 * (level - 1);
    cols = START_W + 2 * (level - 1);

    if (rows > MAX_H) rows = MAX_H;
    if (cols > MAX_W) cols = MAX_W;
}

void generate_maze(void) {
    int stack_x[MAX_W*MAX_H], stack_y[MAX_W*MAX_H];
    int top=0;

    for (int y=0;y<rows;y++)
        for (int x=0;x<cols;x++)
            maze[y][x]='#';

    maze[1][1]=' ';
    stack_x[0]=1;
    stack_y[0]=1;
    top=1;

    int dx[4] = {0, 0, -2, 2};
    int dy[4] = {-2, 2, 0, 0};

    while (top > 0) {
        int cx = stack_x[top-1];
        int cy = stack_y[top-1];

        int options[4];
        int cnt=0;
        for (int d=0;d<4;d++) {
            int nx = cx + dx[d];
            int ny = cy + dy[d];
            if (nx > 0 && nx < cols-1 && ny > 0 && ny < rows-1) {
                if (maze[ny][nx]=='#') {
                    options[cnt]=d;
                    cnt++;
                }
            }
        }

        if (cnt==0) {
            top--;
        }else {
            int d=options[rand()%cnt];
            int nx = cx + dx[d];
            int ny = cy + dy[d];

            maze[cy + dy[d] / 2][cx + dx[d] / 2] = ' ';
            maze[ny][nx]=' ';

            stack_x[top]=nx;
            stack_y[top]=ny;
            top++;
        }
    }

    player_x = 1;
    player_y = 1;

    exit_x = cols-2;
    exit_y = rows-2;

}

void reset_cursor(void) {
    COORD position = {0, 0};
    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), position);
}

void show_cursor(int visible) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;

    if (GetConsoleCursorInfo(console, &info)) {
        info.bVisible = visible;
        SetConsoleCursorInfo(console, &info);
    }
}

void set_color(int color) {
    fflush(stdout);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void find_path(void) {
    static int visited[MAX_H][MAX_W];
    static int prev_x[MAX_H][MAX_W], prev_y[MAX_H][MAX_W];
    static int queue_x[MAX_H * MAX_W], queue_y[MAX_H * MAX_W];
    int head = 0, tail = 0;

    for (int y=0;y<rows;y++) {
        for (int x=0;x<cols;x++) {
            visited[y][x]=0;
            hint[y][x]=0;
        }
    }

    visited[player_y][player_x] = 1;
    queue_x[tail] = player_x;
    queue_y[tail] = player_y;
    tail++;

    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    while (head < tail) {
        int cx = queue_x[head];
        int cy = queue_y[head];
        head++;

        if (cx == exit_x && cy==exit_y) break;

        for (int d=0;d<4;d++) {
            int nx = cx + dx[d];
            int ny = cy + dy[d];

            if (nx >= 0 && nx < cols && ny >= 0 && ny < rows){
                if (maze[ny][nx]!='#' && !visited[ny][nx]) {
                    visited[ny][nx]=1;
                    prev_x[ny][nx]=cx;
                    prev_y[ny][nx]=cy;
                    queue_x[tail]=nx;
                    queue_y[tail]=ny;
                    tail++;
                }
            }
        }
    }

    if (!visited[exit_y][exit_x]) return;

    int x = exit_x;
    int y = exit_y;
    while (x != player_x || y != player_y) {
        hint[y][x]=1;
        int px = prev_x[y][x];
        int py = prev_y[y][x];
        x = px;
        y = py;
    }
}

void draw(int level, int steps,time_t start_time) {
    reset_cursor();

    if (show_hint) find_path();

    printf("Level: %d   Steps: %d   Time:%lds       \n\n",
        level, steps, (long)(time(NULL) - start_time));

    for (int y=0;y<rows;y++) {
        for (int x=0;x<cols;x++){
            if (x==player_x && y==player_y) {
                set_color(10);
                putchar('@');
                set_color(7);
            } else if (x==exit_x && y==exit_y) {
                set_color(14);
                putchar('E');
                set_color(7);
            } else if (maze[y][x]=='#') {
                set_color(9);
                putchar(maze[y][x]);
                set_color(7);
            } else if (show_hint && hint[y][x]) {
                set_color(11);
                putchar('.');
                set_color(7);
            } else {
                putchar(maze[y][x]);
            }
        }

        putchar('\n');
    }

    printf("\nWASD / Arrows - Move | H - Hint | R - Restart | Q - Quit\n");

    fflush(stdout);
}

int main(void) {
    int level=1;
    int steps=0;
    time_t start_time;

    srand((unsigned)time(NULL));
    generate_maze();
    start_time = time(NULL);

    system("cls"); ///printf("\033[H\033[J");

    show_cursor(0);

    while (1){

        long last_shown = -1;
        while (!_kbhit()) {
            long elapsed = (long)(time(NULL) - start_time);

            if (elapsed != last_shown){
                draw(level, steps, start_time);
                last_shown = elapsed;
            }

            Sleep(50);
        }

        int key =_getch();

        if (key==0 || key==224) {
            switch (_getch()){
                case 72: key='w'; break;
                case 80: key='s'; break;
                case 75: key='a'; break;
                case 77: key='d'; break;
                default: key=0; break;
            }
        }

        key = tolower(key);

        if (key == 'q') break;

        if (key == 'r') {
            generate_maze();
            steps=0;
            start_time = time(NULL);
            continue;
        }

        if (key=='h') {
            show_hint = !show_hint;
            continue;
        }

        int new_x = player_x;
        int new_y = player_y;

        if (key=='w') new_y--;
        if (key=='s') new_y++;
        if (key=='a') new_x--;
        if (key=='d') new_x++;

        //printf("Target: x=%d y=%d code=%d   \n", new_x, new_y, maze[new_y][new_x]);
        ///printf("key=%d  pos=(%d,%d)  target=(%d,%d)  cell=%d          \n",
        ///key, player_x, player_y, new_x, new_y, maze[new_y][new_x]);


        if (new_x != player_x || new_y != player_y) {
            if(new_x >=0 && new_x < cols &&
                new_y >= 0 && new_y < rows &&
                maze[new_y][new_x] != '#') {

                player_x = new_x;
                player_y = new_y;
                steps++;
            }
        }

        if (player_x == exit_x && player_y == exit_y) {
            draw(level, steps, start_time);

            printf("\nYou completed level %d!\n", level);
            printf("Steps: %d\n", steps);
            printf("Time: %lds\n", (long)(time(NULL) - start_time));
            printf("\nYou won! Press any key for the next level...\n");
            _getch();

            level++;
            steps = 0;
            set_size_for_level(level);
            generate_maze();
            start_time = time(NULL);

            system("cls");
        }
    }

    show_cursor(1);
    set_color(7);

    system("cls");
    printf("Thanks for playing!\n");

    return 0;
}
