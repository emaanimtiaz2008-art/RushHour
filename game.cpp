#include "util.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
const int rows = 20;
const int cols = 20;
const int cell = 35;
const int board_x = 90;
const int board_y = 55;
const int max_passengers = 5;
const int max_cars = 5;
int board[rows][cols];
int taxi_row = 0, taxi_col = 0;
int taxi_colour = 0;
int score = 0;
int seconds_left = 180;
int timer_ticks = 0;
int car_move_ticks = 0;
int cars_on_board = 3;
int game_state = 0;
int passenger_count = 3;
int passenger_row[max_passengers];
int passenger_col[max_passengers];
int passenger_active[max_passengers];
int passenger_picked[max_passengers];
int destination_row = -1, destination_col = -1;
int other_car_row[max_cars];
int other_car_col[max_cars];
int other_car_direction[max_cars];
int other_car_active[max_cars];
int name_length = 0;
char player_name[30] = "";
string message = "Choose a taxi to start!";
bool show_scores = false;
bool game_won = false;


int random_number(int low,int high)
 {
    return low+rand()%(high - low + 1);
}
bool inside_board(int r,int c)
 {
    return (r>=0 && r<rows && c>=0 && c<cols);
 }
bool is_road(int r, int c)
 {
    if (!inside_board(r,c)) return false;
    return board[r][c]==1;
}
bool car_at(int r,int c) 
{
    int i;
    for (i=0; i<cars_on_board;i++) {
        if (other_car_active[i] && other_car_row[i]==r && other_car_col[i]==c)
            return true;
    }
    return false;
    }
bool passenger_at(int r,int c)
 {
    int i;
    for (i=0;i<passenger_count;i++) {
        if (passenger_active[i] && !passenger_picked[i] && passenger_row[i] == r && passenger_col[i] == c)
            return true;
    }
    return false;
}
void make_board()
 {
    int r,c;
    for (r=0;r<rows;r++) {
        for (c=0;c<cols;c++) {
            if (r % 3==0 || c % 3==0 || (r % 3 == 1 && c % 3 == 1))
                board[r][c] = 1;
            else
                board[r][c] = 0;
        }
    }
}
void random_road_position(int* r, int* c)
 {
    do {
        *r=random_number(0, rows - 1);
        *c=random_number(0, cols - 1);
    } while (!is_road(*r, *c));
}
void place_passengers() 
{
    int i, r, c;
    passenger_count=random_number(3,5);
    for (i=0;i<max_passengers;i++) 
    {
        passenger_active[i]=0;
        passenger_picked[i]=0;
    }
    for (i=0;i<passenger_count;i++)
     {
        do {
            random_road_position(&r, &c);
        } while ((r==taxi_row && c==taxi_col) || car_at(r, c) || passenger_at(r, c));
        passenger_row[i]=r;
        passenger_col[i]=c;
        passenger_active[i]=1;
        passenger_picked[i]=0;
    }
}
void place_cars() {
    int i,r,c;
    for (i=0;i<max_cars;i++) other_car_active[i] = 0;
    for (i=0;i<cars_on_board;i++) 
    {
        do {
            random_road_position(&r,&c);
        }
        while ((r==taxi_row && c==taxi_col) || car_at(r, c) || passenger_at(r, c));
        other_car_row[i]=r;
        other_car_col[i]=c;
        other_car_direction[i]=random_number(0, 3);
        other_car_active[i]=1;
    }
}
void set_destination() 
{
    int r, c;
    do {
        random_road_position(&r, &c);
    }
    while ((r==taxi_row && c==taxi_col) || car_at(r, c));
    destination_row=r;
    destination_col=c;
}
void start_game() {
    make_board();
    taxi_row = 0;
    taxi_col = 0;
    taxi_colour = (taxi_colour == 2) ? random_number(0, 1) : taxi_colour;
    score = 0;
    seconds_left = 180;
    timer_ticks = 0;
    car_move_ticks = 0;
    cars_on_board = 3;
    destination_row = -1;
    destination_col = -1;
    place_cars();
    place_passengers();
    game_state = 2;
    message = "find a passenger stand next to them and press SPACE to pick them up";

}
void draw_other_car(int r, int c, int index) {
    int x = board_x + c * cell;
    int y = board_y + (rows - 1 - r) * cell;
    float* body = colors[BLUE];
    if (index % 3 == 1) body = colors[GREEN];
    if (index % 3 == 2) body = colors[ORANGE];
    DrawRoundRect(x + 6, y + 7, cell - 12, cell - 14, body, 5);
    DrawRectangle(x + 11, y + 13, cell - 22, cell - 26, colors[LIGHT_BLUE]);
    DrawCircle(x + 10, y + 7, 3, colors[BLACK]);
    DrawCircle(x + cell - 10, y + 7, 3, colors[BLACK]);
}
void draw_person(int r, int c, bool destination) {
    int x = board_x + c * cell + cell / 2;
    int y = board_y + (rows - 1 - r) * cell + cell / 2;
    float* colour = destination ? colors[GREEN] : colors[BLACK];
    DrawCircle(x, y + 7, 5, colour);
    DrawLine(x, y + 2, x, y - 8, 3, colour);
    DrawLine(x, y - 2, x - 6, y - 8, 2, colour);
    DrawLine(x, y - 2, x + 6, y - 8, 2, colour);
    DrawLine(x, y - 8, x - 5, y - 15, 2, colour);
    DrawLine(x, y - 8, x + 5, y - 15, 2, colour);
}
void draw_board() {
    int r, c, i;
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            int x = board_x + c * cell;
            int y = board_y + (rows - 1 - r) * cell;
            if (board[r][c] == 1)
                DrawRectangle(x, y, cell - 1, cell - 1, colors[WHITE]);
            else
                DrawRectangle(x, y, cell - 1, cell - 1, colors[BLACK]);
            DrawRectangle(x, y, cell - 1, 1, colors[GRAY]);
            DrawRectangle(x, y, 1, cell - 1, colors[GRAY]);
        }
    }
     if (destination_row >= 0)
        draw_person(destination_row, destination_col, true);
    for (i = 0; i < passenger_count; i++) {
        if (passenger_active[i] && !passenger_picked[i])
            draw_person(passenger_row[i], passenger_col[i], false);
    }
    for (i = 0; i < cars_on_board; i++) {
        if (other_car_active[i])
            draw_other_car(other_car_row[i], other_car_col[i], i);
    }
    draw_taxi(taxi_row, taxi_col);
}
void read_leaderboard() {
    ifstream file("highscores.txt");
    string n;
    int s;
    cout << "\n TOP SCORES \n";
    if (!file) {
        cout << "no scores saved yet\n";
    } else {
        int count = 0;
        while (file >> n >> s && count < 5) {
            cout << count + 1 << ". " << n << " - " << s << "\n";
            count++;
        }
        if (count == 0) cout << "no scores saved yet\n";
    }
    file.close();
    cout << "---\n";
}
void save_score() {
    string names[6];
    int scores[6];
    int count = 0, i, j;
    ifstream in_file("highscores.txt");
    while (count < 5 && in_file >> names[count] >> scores[count])
        count++;
    in_file.close();
    names[count] = player_name;
    scores[count] = score;
    count++;
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (scores[j] > scores[i]) {
                int temp_score = scores[i];
                scores[i] = scores[j];
                scores[j] = temp_score;
                string temp_name = names[i];
                names[i] = names[j];
                names[j] = temp_name;
            }
        }
    }
    ofstream out_file("highscores.txt");
    for (i = 0; i < count && i < 5; i++)
        out_file << names[i] << " " << scores[i] << "\n";
    out_file.close();
}
void finish_game() {
    if (game_state != 2) return;
    game_won = (score >= 100);
    save_score();
    game_state = 3;
    if (game_won) message = "YOU WIN you scored 100 or more points";
    else message = "time is over try again to reach 100 points";
}
void move_taxi(int* row, int* col, int dr, int dc) {
    int new_row = *row + dr;
    int new_col = *col + dc;
    if (!is_road(new_row, new_col)) {
        score -= (taxi_colour == 0) ? 4 : 2;
        message = "you hit a building points deducted";
        return;
    }
    if (car_at(new_row, new_col)) {
        score -= (taxi_colour == 0) ? 2 : 3;
        message = "you hit another car points deducted";
        return;
    }
    *row = new_row;
    *col = new_col;
    message = "keep driving";
}
void move_other_cars() {
    int i, tries, direction, new_row, new_col;
    for (i = 0; i < cars_on_board; i++) {
        if (!other_car_active[i]) continue;
        for (tries = 0; tries < 4; tries++) {
            direction = random_number(0, 3);
            new_row = other_car_row[i];
            new_col = other_car_col[i];
            if (direction == 0) new_row--;
            if (direction == 1) new_row++;
            if (direction == 2) new_col--;
            if (direction == 3) new_col++;
            if (is_road(new_row, new_col) &&
                !(new_row == taxi_row && new_col == taxi_col)) {
                other_car_row[i] = new_row;
                other_car_col[i] = new_col;
                other_car_direction[i] = direction;
                break;
            }
        }
    }
}
void check_passenger_collision() {
    if (passenger_at(taxi_row, taxi_col)) {
        score -= 5;
        message = "you hit a person 5 points deducted";
        int i;
        for (i = 0; i < passenger_count; i++) {
            if (passenger_active[i] && !passenger_picked[i] &&
                passenger_row[i] == taxi_row && passenger_col[i] == taxi_col) {
                random_road_position(&passenger_row[i], &passenger_col[i]);
                break;
            }
        }
    }
}
void use_spacebar() {
    int i;
    if (destination_row >= 0) {
        if (taxi_row == destination_row && taxi_col == destination_col) {
            score += 10;
            destination_row = -1;
            destination_col = -1;
            message = "passenger delivered! +10 points.";
            place_passengers();
            if (score >= 100) finish_game();
        } else {
            message = "take the passenger to the green destination first.";
        }
        return;
    }
    for (i = 0; i < passenger_count; i++) {
        if (passenger_active[i] && !passenger_picked[i]) {
            int distance = ABS(taxi_row - passenger_row[i]) +
                           ABS(taxi_col - passenger_col[i]);
            if (distance == 1 || distance == 0) {
                passenger_picked[i] = 1;
                set_destination();
                message = "passenger picked up go to the green destination";
                return;
            }
        }
    }
    message = "move next to a waiting passenger, then press space";
}
void draw_menu() {
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    draw_text(300, 735, "RUSH HOUR TAXI ", colors[YELLOW]);
    draw_text(270, 660, "1. view leaderboard", colors[PINK]);
    draw_text(270, 615, "2. random taxi colour", colors[PURPLE]);
    draw_text(270, 570, "3. yellow taxi", colors[ORANGE]);
    draw_text(270, 525, "4. red taxi", colors[RED]);
    draw_text(270, 455, "after choosing a taxi enter your name", colors[LIGHT_BLUE]);
    draw_text(270, 405, "arrow keys: drive     SPACE: pick up & drop off", colors[BLUE]);
    draw_text(270, 355, "deliver passengers and score 100 points in 3 minutes", colors[PINK]);
    draw_text(270, 305, "press ESC to exit", colors[RED]);
    if (show_scores) {
        draw_text(350, 220, "leaderboard is shown in the terminal", colors[GREEN]);
    }
    glutSwapBuffers();
}
void game_display() {
    glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    if (game_state == 0) {
        draw_menu();
        return;
    }
    if (game_state == 1) {
        draw_text(300, 650, "ENTER YOUR NAME", colors[YELLOW]);
        draw_text(300, 590, string(player_name), colors[WHITE]);
        draw_text(300, 520, "press ENTER to start BACKSPACE removes a letter", colors[WHITE]);
        draw_text(300, 470, "use one word for your name in the leaderboard", colors[LIGHT_BLUE]);
        glutSwapBuffers();
        return;
    }
    if (game_state == 2 || game_state == 3) {
        draw_board();
        draw_text(90, 815, "RUSH HOUR", colors[YELLOW]);
        draw_text(300, 815, "player: " + string(player_name), colors[WHITE]);
        draw_text(590, 815, "score: " + Num2Str(score), colors[GREEN]);
        draw_text(810, 815, "time: " + Num2Str(seconds_left), colors[WHITE]);
        draw_text(90, 20, message, colors[YELLOW]);
        draw_text(720, 20, "SPACE = action", colors[WHITE]);
        if (game_state == 3) {
            draw_text(350, 420, game_won ? "YOU WIN" : "TIME UP", colors[YELLOW]);
            draw_text(300, 380, "press ESC to close the game.", colors[WHITE]);
        }
    }
    glutSwapBuffers();
}
void non_printable_keys(int key, int x, int y) {
    if (game_state != 2) return;
    if (key == GLUT_KEY_LEFT) move_taxi(&taxi_row, &taxi_col, 0, -1);
    else if (key == GLUT_KEY_RIGHT) move_taxi(&taxi_row, &taxi_col, 0, 1);
    else if (key == GLUT_KEY_UP) move_taxi(&taxi_row, &taxi_col, -1, 0);
    else if (key == GLUT_KEY_DOWN) move_taxi(&taxi_row, &taxi_col, 1, 0);
    check_passenger_collision();
    glutPostRedisplay();
}
void printable_keys(unsigned char key, int x, int y) {
    if (key == KEY_ESC) exit(0);
    if (game_state == 0) {
        if (key == '1') {
            read_leaderboard();
            show_scores = true;
        } else if (key == '2') {
            taxi_colour = 2;
            game_state = 1;
            name_length = 0;
            player_name[0] = '\0';
        } else if (key == '3') {
            taxi_colour = 0;
            game_state = 1;
            name_length = 0;
            player_name[0] = '\0';
        } else if (key == '4') {
            taxi_colour = 1;
            game_state = 1;
            name_length = 0;
            player_name[0] = '\0';
        }
    } else if (game_state == 1) {
        if (key == 13 && name_length > 0) {
            start_game();
        } else if (key == 8 && name_length > 0) {
            name_length--;
            player_name[name_length] = '\0';
        } else if (key >= 32 && key <= 126 && name_length < 28) {
            player_name[name_length] = key;
            name_length++;
            player_name[name_length] = '\0';
        }
    } else if (game_state == 2) {
        if (key == ' ') use_spacebar();
    }
    glutPostRedisplay();
}
void Timer(int unused) {
    if (game_state == 2) {
        timer_ticks++;
        car_move_ticks++;
        if (car_move_ticks >= 5) {
            move_other_cars();
            car_move_ticks = 0;
        }
        if (timer_ticks >= 10) {
            seconds_left--;
            timer_ticks = 0;
            if (seconds_left <= 0) finish_game();
        }
    }
    glutPostRedisplay();
    glutTimerFunc(100, Timer, 0);
}
void mouse_moved(int x, int y) {
    glutPostRedisplay();
}
void mouse_pressed_and_moved(int x, int y) {
    glutPostRedisplay();
}
void mouse_clicked(int button, int state, int x, int y) {
    glutPostRedisplay();
}
void set_canvas_size(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
int main(int argc, char* argv[]) {
    int window_width = 1020;
    int window_height = 840;
    InitRandomizer();
    srand((unsigned int)time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(window_width, window_height);
    glutCreateWindow("Rush Hour - Taxi Driver");
    set_canvas_size(window_width, window_height);
    glutDisplayFunc(game_display);
    glutSpecialFunc(non_printable_keys);
    glutKeyboardFunc(printable_keys);
    glutMouseFunc(mouse_clicked);
    glutPassiveMotionFunc(mouse_moved);
    glutMotionFunc(mouse_pressed_and_moved);
    glutTimerFunc(100, Timer, 0);
    glutMainLoop();
    return 0;
}
