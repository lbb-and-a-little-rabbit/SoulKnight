#include "CGs.h"

CGs::CGs(sf::RenderWindow& window,ProgramStatus& pgs) : window(window),pgs(pgs),font("assets/fonts/uifont.ttf"),text(font) {}

void CGs::run(){
    switch (pgs.gameInformation.CGcount){
    case 0:{
        BootCG(); 
        break;
    }
    
    default:
        break;
    }
}

void CGs::BootCG(){
    sf::Texture iconTex, logoTex;
    if (!iconTex.loadFromFile("assets/textures/logos/icon.png") ||
        !logoTex.loadFromFile("assets/textures/logos/logo.png"))
    {
        std::cout << "Image load failed\n";
        exit(-1);
    }

    sf::Sprite sprite(iconTex);
    sprite.setOrigin({iconTex.getSize().x / 2.f,
                     iconTex.getSize().y / 2.f});
    sprite.setPosition({640.f, 360.f});

    // ===== 加载字体 =====
    text.setCharacterSize(40);
    text.setFillColor(sf::Color::Magenta);

    // ===== 加载音效 =====
    sf::Music music;
    if (!music.openFromFile("assets/sounds/boot.mp3"))
    {
        std::cout << "Music load failed\n";
        exit(-1);
    }
    music.play();

    // ===== Shader =====
    sf::Shader shader;
    if (!shader.loadFromFile("assets/shaders/boot.frag",
                             sf::Shader::Type::Fragment))
    {
        std::cout << "Shader load failed\n";
        exit(-1);
    }

    sf::Clock clock;

    while (window.isOpen()){
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()) {
                pgs.gameStatus=GameStatus::Exit;
                return;
            }
        }

        float time = clock.getElapsedTime().asSeconds();
        shader.setUniform("u_time", time);

        // ===== 时间轴切换 =====
        if (time < 3.0f){
            sprite.setTexture(iconTex, true);

            // 第一幕居中
            sprite.setOrigin({iconTex.getSize().x / 2.f,
                            iconTex.getSize().y / 2.f});
            sprite.setPosition({640.f, 360.f});

            text.setString("Made By SFML");
            text.setPosition({520.f, 600.f});
        }
        else if(time < 6.0f){
            sprite.setTexture(logoTex, true);

            // 第二幕向左上移动
            sprite.setOrigin({logoTex.getSize().x / 2.f,
                            logoTex.getSize().y / 2.f});

            sprite.setPosition({600.f, 350.f});  // ← 改这里

            text.setString("LBB GAMES");
            text.setPosition({500.f, 500.f});
        }
        else {
            pgs.gameStatus=GameStatus::Menu;
            std::cout << "Menu\n";
            break;
        }

        // ===== 冲击放大 =====
        float pulse = 1.0f + 0.1f * sin(time * 3.0f);
        sprite.setScale({pulse, pulse});

        window.clear(sf::Color::Black);
        window.draw(sprite, &shader);
        window.draw(text);
        window.display();
    }
    
}