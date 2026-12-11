#include "../../include/entities/Table.hpp"
Table::Table(const sf::Vector2f& p,const sf::Vector2f& s) : bounds_(p.x,p.y,s.x,s.y) {
    float r=19.f; pockets_.push_back(Pocket{sf::Vector2f(p.x,p.y),r}); pockets_.push_back(Pocket{sf::Vector2f(p.x+s.x/2.f,p.y),r}); pockets_.push_back(Pocket{sf::Vector2f(p.x+s.x,p.y),r}); pockets_.push_back(Pocket{sf::Vector2f(p.x,p.y+s.y),r}); pockets_.push_back(Pocket{sf::Vector2f(p.x+s.x/2.f,p.y+s.y),r}); pockets_.push_back(Pocket{sf::Vector2f(p.x+s.x,p.y+s.y),r});
}
void Table::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shadow(sf::Vector2f(bounds_.width+42.f,bounds_.height+42.f)); shadow.setPosition(bounds_.left-21.f,bounds_.top-21.f); shadow.setFillColor(sf::Color(0,0,0,100)); target.draw(shadow);
    sf::RectangleShape wood(sf::Vector2f(bounds_.width+36.f,bounds_.height+36.f)); wood.setPosition(bounds_.left-18.f,bounds_.top-18.f); wood.setFillColor(sf::Color(105,57,28)); wood.setOutlineThickness(5.f); wood.setOutlineColor(sf::Color(61,34,20)); target.draw(wood);
    sf::RectangleShape rail(sf::Vector2f(bounds_.width+12.f,bounds_.height+12.f)); rail.setPosition(bounds_.left-6.f,bounds_.top-6.f); rail.setFillColor(sf::Color(20,91,53)); rail.setOutlineThickness(3.f); rail.setOutlineColor(sf::Color(13,52,34)); target.draw(rail);
    sf::RectangleShape felt(sf::Vector2f(bounds_.width,bounds_.height)); felt.setPosition(bounds_.left,bounds_.top); felt.setFillColor(sf::Color(24,112,67)); target.draw(felt);
    sf::RectangleShape inner(sf::Vector2f(bounds_.width-12.f,bounds_.height-12.f)); inner.setPosition(bounds_.left+6.f,bounds_.top+6.f); inner.setFillColor(sf::Color(28,121,73)); target.draw(inner);
    sf::RectangleShape line(sf::Vector2f(1.5f,bounds_.height-24.f)); line.setPosition(bounds_.left+bounds_.width*0.25f,bounds_.top+12.f); line.setFillColor(sf::Color(205,225,205,100)); target.draw(line);
    sf::CircleShape spot(3.f); spot.setOrigin(3.f,3.f); spot.setPosition(bounds_.left+bounds_.width*0.25f,bounds_.top+bounds_.height/2.f); spot.setFillColor(sf::Color(220,230,220,170)); target.draw(spot);
    for(std::size_t i=0;i<pockets_.size();++i) { sf::CircleShape hole(pockets_[i].radius+4.f); hole.setOrigin(pockets_[i].radius+4.f,pockets_[i].radius+4.f); hole.setPosition(pockets_[i].position); hole.setFillColor(sf::Color(8,9,9)); hole.setOutlineThickness(2.f); hole.setOutlineColor(sf::Color(40,25,15)); target.draw(hole); sf::CircleShape depth(pockets_[i].radius-4.f); depth.setOrigin(pockets_[i].radius-4.f,pockets_[i].radius-4.f); depth.setPosition(pockets_[i].position.x,pockets_[i].position.y+2.f); depth.setFillColor(sf::Color(0,0,0)); target.draw(depth); }
    for(int i=1;i<=3;++i) { float x=bounds_.left+bounds_.width*i/4.f; sf::CircleShape diamond(4.f,4); diamond.setOrigin(4.f,4.f); diamond.setPosition(x,bounds_.top-12.f); diamond.setFillColor(sf::Color(225,205,160)); target.draw(diamond); diamond.setPosition(x,bounds_.top+bounds_.height+12.f); target.draw(diamond); }
}
const sf::FloatRect& Table::getBounds()const{return bounds_;} const std::vector<Pocket>& Table::getPockets()const{return pockets_;}
bool Table::containsBallPosition(const sf::Vector2f&p,float r)const{return p.x-r>=bounds_.left && p.x+r<=bounds_.left+bounds_.width && p.y-r>=bounds_.top && p.y+r<=bounds_.top+bounds_.height;}
bool Table::isNearPocketOpening(const sf::Vector2f&p,float extra)const{for(std::size_t i=0;i<pockets_.size();++i){float dx=p.x-pockets_[i].position.x,dy=p.y-pockets_[i].position.y;if(dx*dx+dy*dy<(pockets_[i].radius+extra)*(pockets_[i].radius+extra))return true;}return false;}
