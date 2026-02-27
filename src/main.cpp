#include "assemble.h"
#include "CGs.h"

int main(int argc, char** argv){
    sf::RenderWindow window(sf::VideoMode({1280,720}),"Soul Knight");
    ProgramStatus programStatus(GameStatus::CG);
    programStatus.gameInformation.CGcount=0;
    
    while(programStatus.gameStatus!=GameStatus::Exit){
        if(programStatus.gameStatus==GameStatus::CG){
            CGs cgs(window,programStatus.gameInformation.CGcount);
            cgs.run();
        }
    }
}