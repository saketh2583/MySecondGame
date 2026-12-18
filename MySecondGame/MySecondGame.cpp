
#include <SFML/Graphics.hpp>
#include <optional>
#include <windows.h>
#include "Graphics/Texture.h"



int main()
{
    // Create game window
    sf::RenderWindow window(
        sf::VideoMode({ 800, 600 }),
        "Batsman Animation"
    );

    // Load batsman sprite sheet
	Texture batsmanIdleTexture("../../../assets/batsman_idle_sprite.png", { 50, 50 }, true);
	Texture batsmanLeftShotTexture("../../../assets/batsman_leftshot_sprite.png", { 50, 50 });
	Texture batsmanRightShotTexture("../../../assets/batsman_rightshot_sprite.png", { 50, 50 });

	Texture currentTexture = batsmanIdleTexture;
	Texture defaultTexture = batsmanIdleTexture;
	sf::Sprite batsman(currentTexture.getTexture());
	currentTexture.applyTo(batsman);
    batsman.setScale({ 4.f, 4.f });
    batsman.setPosition({ 300.f, 300.f });

    // Animation variables
    sf::Clock animationClock;

    const sf::Time frameDuration =
        sf::milliseconds(500);

	int currentFrame = 0;

    // Game loop
    while (window.isOpen())
    {
        // Handle events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Right) {
					currentTexture = batsmanLeftShotTexture;
				}
				else if (key->code == sf::Keyboard::Key::Left) {
					currentTexture = batsmanRightShotTexture;
                }
                else {
					currentTexture = batsmanIdleTexture;
                }
				currentTexture.applyTo(batsman);
            }
        }

        

        // Update animation
        if (animationClock.getElapsedTime() >= frameDuration)
        {
            if (!currentTexture.setNextFrame(batsman)) {
				currentTexture = defaultTexture;
				currentTexture.applyTo(batsman);
            }

            animationClock.restart();
        }

        // Render
        window.clear(sf::Color::Black);

        window.draw(batsman);

        window.display();
    }

    return 0;
}
