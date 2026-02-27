#pragma once

#include "assemble.h"

class CGs{
    sf::RenderWindow& window;
    int CGcount=-1;
    sf::Font font;
    sf::Text text;

public:
    CGs(sf::RenderWindow& window,int CGcount);
    void run();

    void BootCG();
};