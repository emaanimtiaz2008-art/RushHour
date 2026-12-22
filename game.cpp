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
<<<<<<< HEAD
=======

int random_number(int low,int high) {
    return low+rand()%(high - low + 1);
}
bool inside_board(int r,int c) {
    return (r>=0 && r<rows && c>=0 && c<cols);
}
bool is_road(int r, int c) {
    if (!inside_board(r,c)) return false;
    return board[r][c]==1;
}
bool car_at(int r,int c) {
    int i;
    for (i=0; i<cars_on_board;i++) {
        if (other_car_active[i] && other_car_row[i]==r && other_car_col[i]==c)
            return true;
    }
    return false;
    }
    
>>>>>>> df5e9b1 (new changes)
