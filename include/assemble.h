#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>

#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

#include <cmath>
#include <cstring>

enum GameStatus{
    Exit,
    CG,
    Menu
};

struct GameInformation{
    int CGcount=-1;
};

struct ProgramStatus{
    GameStatus gameStatus;
    GameInformation gameInformation;

    ProgramStatus(GameStatus gs) : gameStatus(gs) {};
};
