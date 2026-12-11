#include "../../include/core/ResourceManager.hpp"

bool ResourceManager::loadFont(const std::string& id, const std::string& path) {
    std::unique_ptr<sf::Font> font(new sf::Font());
    if (!font->loadFromFile(path)) return false;
    fonts_[id] = std::move(font); return true;
}
bool ResourceManager::loadTexture(const std::string& id, const std::string& path) {
    std::unique_ptr<sf::Texture> texture(new sf::Texture());
    if (!texture->loadFromFile(path)) return false;
    textures_[id] = std::move(texture); return true;
}
const sf::Font* ResourceManager::getFont(const std::string& id) const {
    std::map<std::string, std::unique_ptr<sf::Font> >::const_iterator it = fonts_.find(id);
    return it == fonts_.end() ? NULL : it->second.get();
}
const sf::Texture* ResourceManager::getTexture(const std::string& id) const {
    std::map<std::string, std::unique_ptr<sf::Texture> >::const_iterator it = textures_.find(id);
    return it == textures_.end() ? NULL : it->second.get();
}
