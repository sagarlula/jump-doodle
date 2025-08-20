#include <common.hpp>

struct point
{
        int x, y;
};

int main()
{
        srand(time(0));

        sf::RenderWindow app(sf::VideoMode({400, 533}), "Jump Doodle");
        app.setFramerateLimit(60);

        sf::Texture t1, t2, t3;
        std::string assets = ASSETS_PATH;
        [[maybe_unused]] bool okt1 = t1.loadFromFile(assets + "/images/background.png");
        [[maybe_unused]] bool okt2 = t2.loadFromFile(assets + "/images/platform.png");
        [[maybe_unused]] bool okt3 = t3.loadFromFile(assets + "/images/doodle.png");

        sf::Sprite sBackground(t1), sPlat(t2), sPers(t3);

        point plat[20];

        for (int i = 0; i < 10; i++)
        {
                plat[i].x = rand() % 400;
                plat[i].y = rand() % 533;
        }

        int x = 100, y = 100, h = 200;
        float dy = 0;

        while (app.isOpen())
        {
                while (const std::optional<sf::Event> event = app.pollEvent())
                {
                        if (event->is<sf::Event::Closed>())
                                app.close();

                                if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
                        {
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Right)
                                        x += 50;
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Left)
                                        x -= 50;
                        }
                }
                dy += 0.2f;
                y += dy;
                if (y > 500)
                        dy = -10;

                if (y < h)
                        for (int i = 0; i < 10; i++)
                        {
                                y = h;
                                plat[i].y = plat[i].y - dy;
                                if (plat[i].y > 533)
                                {
                                        plat[i].y = 0;
                                        plat[i].x = rand() % 400;
                                }
                        }

                for (int i = 0; i < 10; i++)
                        if ((x + 50 > plat[i].x) && (x + 20 < plat[i].x + 68) && (y + 70 > plat[i].y) && (y + 70 < plat[i].y + 14) && (dy > 0))
                                dy = -10;

                sPers.setPosition({float(x), float(y)});

                app.draw(sBackground);
                app.draw(sPers);
                for (int i = 0; i < 10; i++)
                {
                        sPlat.setPosition({float(plat[i].x), float(plat[i].y)});
                        app.draw(sPlat);
                }

                app.display();
        }

        return 0;
}
