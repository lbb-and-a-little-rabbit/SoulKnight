#pragma once

#include "assemble.h"

class CGs{
    sf::RenderWindow& window;
    ProgramStatus& pgs;
    sf::Font font;
    sf::Text text;

public:
    CGs(sf::RenderWindow& window,ProgramStatus& pgs);
    void run();

    void BootCG();
};