// library
#include <SFML/Graphics.hpp>

// class : player
class Player
{
    // shape
    sf::RectangleShape rectangle;

public:

    // size
    float w = 100.f;
    float h = 100.f;

    // position
    float x;
    float y;

    // speed
    float speed = 300.f;

    // function : update
    void Update(float dt, float window_h)
    {
        // move with keyboard
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W))  y -= speed * dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S))  y += speed * dt;
    
        // limit position
        if      (y - h/2 < 0.f)       y = h/2;
        else if (y + h/2 > window_h)  y = window_h - h/2;
    }

    // function : draw
    void Draw(sf::RenderWindow& window)
    {
        rectangle.setSize({w, h});
        rectangle.setOrigin({0.f, h/2});
        rectangle.setPosition({x, y});
        window.draw(rectangle);
    }
};

// class : obstacles
class Obstacles
{
    // structure : obstacle
    struct Obstacle
    {
        // state
        bool active = false;

        // position
        float x;
        float y;
    };

    // maximum obstacles
    static constexpr int n = 10;

    // array of obstacles
    Obstacle array[n];

    // current obstacle
    int current = 0;

    // size
    float w = 20.f;
    float h = 200.f;

    // speed
    float speed = 600.f;

    // countdown timer
    float duration_start = 1.f;
    float duration       = duration_start;
    float timer          = duration;

    // shape
    sf::RectangleShape rectangle;

public:

    // function : spawn
    void Spawn(float x, float y)
    {
        // set current obstacle
        array[current] = {true, x, y};

        // next obstacle
        current = (current + 1) % n;
    }

    // function : update
    void Update(float dt, float spawn_x, float spawn_y)
    {
        // spawn when timer ends
        timer -= dt;
        if (timer <= 0.f)
        {
            duration *= 0.99f;
            timer     = duration;
            Spawn(spawn_x, spawn_y);
        }

        // move active obstacles
        for (int i = 0;  i < n;  i++)
        {
            // skip inactive obstacles
            if (not array[i].active)
                continue;

            // move
            array[i].x -= speed * dt;

            // inactive when out of window
            if (array[i].x + w < 0.f)
                array[i].active = false;
        }
    }

    // function : draw
    void Draw(sf::RenderWindow& window)
    {
        for (int i = 0;  i < n;  i++)
        {
            // skip inactive obstacles
            if (not array[i].active)
                continue;

            rectangle.setSize({w, h});
            rectangle.setOrigin({0.f, h/2});
            rectangle.setPosition({array[i].x, array[i].y});
            rectangle.setFillColor({0, 170, 255});
            window.draw(rectangle);
        }
    }

    // function : check hit
    bool CheckHit(Player& player)
    {
        for (int i = 0;  i < n;  i++)
        {
            // skip inactive obstacles
            if (not array[i].active)
                continue;

            float x = array[i].x;
            float y = array[i].y;

            if (x + w   >= player.x              and
                x       <= player.x + player.w   and
                y + h/2 >= player.y - player.h/2 and
                y - h/2 <= player.y + player.h/2)
                return true;
        }

        return false;
    }

    // function : reset
    void Reset()
    {
        // timer
        duration = duration_start;
        timer    = duration;

        // array
        for (int i = 0;  i < n;  i++)
            array[i].active = false;
    }
};

// main program
int main()
{
    // create window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Title");

    // create player
    Player player;
    player.x = 50.f;
    player.y = window.getSize().y / 2;

    // create obstacles
    Obstacles obstacles;

    // font & text
    sf::Font font("C:/Windows/Fonts/arial.ttf");
    sf::Text text(font, "Game Over", 60);
    auto bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + 0.5f*bounds.size.x, 0.6f*text.getCharacterSize()});

    // state
    bool gameover = false;

    // start clock
    sf::Clock clock;

    // window loop
    while (window.isOpen())
    {
        // delta time
        float dt = clock.getElapsedTime().asSeconds();
        if (dt >= 1.f / 60.f)
        {
            clock.restart();

            // handle events
            while (auto event = window.pollEvent())
            {
                // on window close
                if (event->is<sf::Event::Closed>())
                {
                    // close window
                    window.close();
                }

                // on window resize
                else if (auto resized = event->getIf<sf::Event::Resized>())
                {
                    // update view
                    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(resized->size))));
                }
            
                // on keyboard press
                else if (auto pressed = event->getIf<sf::Event::KeyPressed>())
                {
                    if (gameover and pressed->scancode == sf::Keyboard::Scan::Escape)
                    {
                        obstacles.Reset();
                        player.y = window.getSize().y / 2;
                        gameover = false;
                    }
                }
            }

            if (not gameover)
            {
                // update
                player   .Update(dt, window.getSize().y);
                obstacles.Update(dt, window.getSize().x, player.y);
    
                // check hit
                gameover = obstacles.CheckHit(player);
            }

            // fill window with color
            window.clear({64, 64, 64});

            // draw
            player   .Draw(window);
            obstacles.Draw(window);
            if (gameover)
            {
                text.setPosition(window.getView().getSize()/2.f);
                window.draw(text);
            }

            // update display
            window.display();
        }
    }

    // program end successfully
    return 0;
}