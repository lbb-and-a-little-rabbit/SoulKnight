#include "assemble.h"
#include "CGs.h"

int main(int argc, char** argv){
    if(argc > 1 && std::string(argv[1]) == "-CGtest"){
        sf::RenderWindow window(sf::VideoMode({1280,720}),"Soul Knight");
        ProgramStatus programStatus(GameStatus::CG);
        programStatus.gameInformation.CGcount=0;
        
        while(programStatus.gameStatus!=GameStatus::Exit){
            if(programStatus.gameStatus==GameStatus::CG){
                CGs cgs(window,programStatus);
                cgs.run();
            }
            else if(programStatus.gameStatus==GameStatus::Menu){
                programStatus.gameStatus=GameStatus::Exit;
            }
        }

        window.close();
    }

    std::cout << "hello world";
}