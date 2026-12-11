#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <map>
#include <memory>
#include <string>

class ResourceManager {
public:
    bool loadFont(const std::string& id, const std::string& path);
    bool loadTexture(const std::string& id, const std::string& path);

    const sf::Font* getFont(const std::string& id) const;
    const sf::Texture* getTexture(const std::string& id) const;

private:
    std::map<std::string, std::unique_ptr<sf::Font> > fonts_;
    std::map<std::string, std::unique_ptr<sf::Texture> > textures_;
};

#endif
