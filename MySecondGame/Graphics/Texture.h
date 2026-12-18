#include <SFML/Graphics.hpp>

class Texture {
private:
    sf::Texture texture;
    sf::Vector2u frameSize;
    unsigned int totalFrames;
    unsigned int currentFrame;
    bool loopAnimation;

public:
    Texture(std::string filename, sf::Vector2u frameSize, bool loopAnimation = false);

    void Texture::setFrame(sf::Sprite& sprite) const;

    bool setNextFrame(sf::Sprite& sprite);

    void applyTo(sf::Sprite& sprite);

    const sf::Texture& getTexture() const;
};