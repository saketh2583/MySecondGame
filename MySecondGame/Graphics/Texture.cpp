#include "Texture.h"

Texture::Texture(std::string filename, sf::Vector2u frameSize, bool loopAnimation)
    : frameSize(frameSize), totalFrames(0), currentFrame(0), loopAnimation(loopAnimation)
{
    // Load sprite sheet
    if (!texture.loadFromFile(filename))
    {
        throw std::runtime_error("Failed to load texture");
    }
    // Get sprite sheet dimensions
    sf::Vector2u sheetSize = texture.getSize();
    // Validate frame dimensions
    if (frameSize.x == 0 || frameSize.y == 0)
        throw std::invalid_argument("Frame size cannot be zero");
    // Check whether frames fit evenly
    if (sheetSize.x % frameSize.x != 0 || sheetSize.y != frameSize.y)
        throw std::invalid_argument("Frames do not fit evenly in the sprite sheet");
    // Calculate total frames
    totalFrames = sheetSize.x / frameSize.x;
}

void Texture::setFrame(sf::Sprite& sprite) const {
    if (currentFrame >= totalFrames)
        throw std::out_of_range("Frame index out of range");
    sprite.setTextureRect(sf::IntRect(
        {
            static_cast<int>(currentFrame * frameSize.x),
            0
        },
                {
                    static_cast<int>(frameSize.x),
                    static_cast<int>(frameSize.y)
                }
    ));
}

bool Texture::setNextFrame(sf::Sprite& sprite) {
    if (loopAnimation || currentFrame < totalFrames - 1) {
        currentFrame = (currentFrame + 1) % totalFrames;
        setFrame(sprite);
        return true;
    }
    return false;
}

void Texture::applyTo(sf::Sprite& sprite) {
    currentFrame = 0;
    setFrame(sprite);
}

const sf::Texture& Texture::getTexture() const
{
    return texture;
}