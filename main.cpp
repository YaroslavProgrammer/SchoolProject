#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <numeric>
int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "");
    window.setVerticalSyncEnabled(true);

    //Определяю вид для камеры игрока
    sf::View camera({ 3000.f, 1800.f }, { 1280.f, 720.f });
    sf::Font pixelFont("PressStart2P.ttf");
    sf::Text counter(pixelFont);

    class building {
        public:
            float posX;
            float posY;
            int earn;
    };
    std::vector<building> buildPos = {}; //список со всеми разм зданиями
    //спрайты
    sf::Texture play("play.png");
    sf::Texture Menu("menu.png");
    sf::Texture exit("exit.png");
    sf::Texture panel("SolarPanel.png");
    sf::Texture worldmap("Map.png");

    sf::Sprite WorldMap(worldmap);
    sf::Sprite SolarPanel(panel);
    sf::Sprite playButton(play);
    sf::Sprite menuButton(Menu);
    sf::Sprite exitButton(exit);
    SolarPanel.setScale({ 0.5f, 0.5f });

    playButton.setPosition({ 300, 400 });
    menuButton.setPosition({ 1180, 0 });
    exitButton.setPosition({ 780, 400 });
    WorldMap.setPosition({ 0, 0 });
    
    enum windowStates {
        menu,
        game
    };
    enum windowStates state = menu;
    sf::Clock clock;
    clock.stop();
    sf::Clock cooldown;
    clock.stop();
    float money = 500;
    float earnPerTick = 0;


    while (window.isOpen())
    {
        sf::Vector2i MousePosition = sf::Mouse::getPosition(window);
        float MousePositionX = MousePosition.x;
        float MousePositionY = MousePosition.y;
        sf::Vector2f MapMousePosition = window.mapPixelToCoords(MousePosition, camera);
        float MapMousePositionX = MapMousePosition.x;
        float MapMousePositionY = MapMousePosition.y;
        while (const std::optional event = window.pollEvent())
        {
            //Когда открыто меню
            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (MousePositionX > 300 && MousePositionX < 500 && MousePositionY > 400 && MousePositionY < 600 && mouseButtonPressed->button == sf::Mouse::Button::Left && state == menu) {
                    state = game;
                    clock.start();
                    cooldown.start();
                }
            }
            if (MousePositionX > 780 && MousePositionX < 980 && MousePositionY > 400 && MousePositionY < 600 && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && state == menu) {
                window.close();
            }

            // Когда игра запущена
            if (state == game) {
                if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouseButtonPressed->button == sf::Mouse::Button::Left && cooldown.getElapsedTime().asSeconds() > 1) {

                        int tileIndexX = MapMousePositionX / 200;
                        int tileIndexY = MapMousePositionY / 200;
                        if (tileIndexX >= 6 && tileIndexX <= 24 && money > 50) {
                            sf::Vector2f newPos(tileIndexX * 200, tileIndexY * 200);
                            building solar_panel;
                            solar_panel.posX = newPos.x;
                            solar_panel.posY = newPos.y;
                            solar_panel.earn = 1;
                            money -= 50; //вычитаем деньги за строительство солн панели
                            buildPos.push_back(solar_panel);

                            /*
                            for (int i = 0; i < buildPos.size(); i++) {
                                std::cout << buildPos[i].x;
                            }
                            std::cout << '\n'; //- код для дебаггинга
                            */
                        }
                    }
                }
                if (MousePositionX > 1180 && MousePositionX < 1280 && MousePositionY > 0 && MousePositionY < 100 && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                    state = menu;
                    clock.restart();
                    clock.stop();
                    cooldown.restart();
                    cooldown.stop();
                }
                if (const auto* mouseWheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                    if (mouseWheel->delta > 0 && camera.getSize().x > 800) {
                        camera.zoom(0.95f);
                    }
                    else if (mouseWheel->delta < 0 && camera.getSize().x < 6000) {
                        camera.zoom(1.1f);
                    }
                }
                if (const auto* button = event->getIf<sf::Event::KeyPressed>()) {
                    if (button->scancode == sf::Keyboard::Scan::Right) {
                        camera.move({ 100, 0 });
                    }
                    else if (button->scancode == sf::Keyboard::Scan::Left) {
                        camera.move({ -100, 0 });
                    }
                    else if (button->scancode == sf::Keyboard::Scan::Up) {
                        camera.move({ 0, -100 });
                    }
                    else if (button->scancode == sf::Keyboard::Scan::Down) {
                        camera.move({ 0, 100 });
                    }
                }
                if (camera.getSize().x >= 6000) camera.setSize({ 6000, 3600 });
            }
        }
        if (state == menu) {
            window.setView(window.getDefaultView());
            window.clear(sf::Color(60, 15, 255, 255));
            window.draw(playButton);
            window.draw(exitButton);
            window.display();
        }
        else if (state == game) {
            window.clear();
            window.setView(camera);
            window.draw(WorldMap);

            earnPerTick = std::accumulate(buildPos.begin(), buildPos.end(), 0.0, [](float acc, const building& build) {return acc + build.earn; });
            for (int i = 0; i < buildPos.size(); i++) {
                SolarPanel.setPosition({ buildPos[i].posX, buildPos[i].posY });
                SolarPanel.move({ -30, -20 });
                window.draw(SolarPanel);
                
                /*
                sf::CircleShape test({100.f});
                test.setPosition({ MapMousePositionX, MapMousePositionY });
                window.draw(test);
                */ //для деббагинга кружок чтобы показать где мышь реально находится
            }
            if (clock.getElapsedTime().asSeconds() >= 1) {
                money += earnPerTick;
                clock.restart();
                
            }
            counter.setString(std::to_string(money));
                
           
            window.setView(window.getDefaultView());
            window.draw(menuButton);
            window.draw(counter);
            window.display();
        }
    }
}