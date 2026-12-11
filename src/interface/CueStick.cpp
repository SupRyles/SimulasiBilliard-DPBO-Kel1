#include "../../include/interface/CueStick.hpp"
#include <cmath>
#include <algorithm>

namespace {
const float PI = 3.14159265f;
const float EPSILON = 0.0001f;

float dot(const sf::Vector2f& a, const sf::Vector2f& b) {
    return a.x * b.x + a.y * b.y;
}

float length(const sf::Vector2f& value) {
    return std::sqrt(dot(value, value));
}

sf::Vector2f normalized(const sf::Vector2f& value) {
    const float magnitude = length(value);
    if (magnitude <= EPSILON) return sf::Vector2f(0.f, 0.f);
    return sf::Vector2f(value.x / magnitude, value.y / magnitude);
}

float distanceToTableEdge(const sf::Vector2f& origin,
                          const sf::Vector2f& direction,
                          const sf::FloatRect& bounds,
                          float radius) {
    float distance = 100000.f;

    if (direction.x > EPSILON) {
        distance = std::min(distance,
            (bounds.left + bounds.width - radius - origin.x) / direction.x);
    } else if (direction.x < -EPSILON) {
        distance = std::min(distance,
            (bounds.left + radius - origin.x) / direction.x);
    }

    if (direction.y > EPSILON) {
        distance = std::min(distance,
            (bounds.top + bounds.height - radius - origin.y) / direction.y);
    } else if (direction.y < -EPSILON) {
        distance = std::min(distance,
            (bounds.top + radius - origin.y) / direction.y);
    }

    return std::max(0.f, distance);
}

struct RayHit {
    float distance;
    const Ball* ball;
    sf::Vector2f center;
    sf::Vector2f wallNormal;

    RayHit() : distance(0.f), ball(NULL), center(0.f, 0.f),
               wallNormal(0.f, 0.f) {}
};

sf::Vector2f getWallNormal(const sf::Vector2f& center,
                           const sf::FloatRect& bounds,
                           float radius) {
    const float leftDistance = std::abs(center.x - (bounds.left + radius));
    const float rightDistance = std::abs(
        center.x - (bounds.left + bounds.width - radius));
    const float topDistance = std::abs(center.y - (bounds.top + radius));
    const float bottomDistance = std::abs(
        center.y - (bounds.top + bounds.height - radius));
    const float smallest = std::min(std::min(leftDistance, rightDistance),
                                    std::min(topDistance, bottomDistance));

    if (smallest == leftDistance) return sf::Vector2f(1.f, 0.f);
    if (smallest == rightDistance) return sf::Vector2f(-1.f, 0.f);
    if (smallest == topDistance) return sf::Vector2f(0.f, 1.f);
    return sf::Vector2f(0.f, -1.f);
}

RayHit findFirstHit(const sf::Vector2f& origin,
                    const sf::Vector2f& direction,
                    const sf::FloatRect& bounds,
                    float movingRadius,
                    const std::vector<Ball>& balls,
                    int ignoredBallNumber) {
    RayHit result;
    result.distance = distanceToTableEdge(origin, direction, bounds, movingRadius);

    for (std::size_t i = 0; i < balls.size(); ++i) {
        const Ball& candidate = balls[i];
        if (candidate.getNumber() == 0 ||
            candidate.getNumber() == ignoredBallNumber ||
            candidate.getState() == BallState::Pocketed) continue;

        const sf::Vector2f offset = origin - candidate.getPosition();
        const float combinedRadius = movingRadius + candidate.getRadius();
        const float b = dot(offset, direction);
        const float c = dot(offset, offset) - combinedRadius * combinedRadius;
        const float discriminant = b * b - c;
        if (discriminant < 0.f) continue;

        const float t = -b - std::sqrt(discriminant);
        if (t > 0.5f && t < result.distance) {
            result.distance = t;
            result.ball = &candidate;
        }
    }

    result.center = origin + direction * result.distance;
    if (!result.ball) {
        result.wallNormal = getWallNormal(result.center, bounds, movingRadius);
    }
    return result;
}

void drawDashedLine(sf::RenderTarget& target,
                    const sf::Vector2f& start,
                    const sf::Vector2f& end,
                    const sf::Color& color,
                    float dashLength = 10.f,
                    float gapLength = 6.f) {
    const sf::Vector2f delta = end - start;
    const float totalLength = length(delta);
    if (totalLength <= EPSILON) return;

    const sf::Vector2f direction = delta / totalLength;
    float position = 0.f;
    while (position < totalLength) {
        const float segmentEnd = std::min(position + dashLength, totalLength);
        sf::Vertex dash[] = {
            sf::Vertex(start + direction * position, color),
            sf::Vertex(start + direction * segmentEnd, color)
        };
        target.draw(dash, 2, sf::Lines);
        position = segmentEnd + gapLength;
    }
}

void drawArrowLine(sf::RenderTarget& target,
                   const sf::Vector2f& start,
                   const sf::Vector2f& end,
                   const sf::Color& color) {
    drawDashedLine(target, start, end, color, 9.f, 5.f);

    const sf::Vector2f direction = normalized(end - start);
    if (length(direction) <= EPSILON) return;

    const sf::Vector2f perpendicular(-direction.y, direction.x);
    const sf::Vector2f base = end - direction * 13.f;
    sf::ConvexShape arrowHead;
    arrowHead.setPointCount(3);
    arrowHead.setPoint(0, end);
    arrowHead.setPoint(1, base + perpendicular * 5.5f);
    arrowHead.setPoint(2, base - perpendicular * 5.5f);
    arrowHead.setFillColor(color);
    target.draw(arrowHead);

    sf::CircleShape endpoint(3.f);
    endpoint.setOrigin(3.f, 3.f);
    endpoint.setPosition(end);
    endpoint.setFillColor(color);
    target.draw(endpoint);
}

void drawImpactMarker(sf::RenderTarget& target,
                      const sf::Vector2f& position,
                      const sf::Color& color = sf::Color(255, 218, 135, 235)) {
    sf::CircleShape halo(7.f);
    halo.setOrigin(7.f, 7.f);
    halo.setPosition(position);
    halo.setFillColor(sf::Color(color.r, color.g, color.b, 35));
    halo.setOutlineThickness(1.5f);
    halo.setOutlineColor(color);
    target.draw(halo);

    sf::CircleShape center(2.f);
    center.setOrigin(2.f, 2.f);
    center.setPosition(position);
    center.setFillColor(sf::Color(255, 250, 225));
    target.draw(center);
}

void drawGhostBall(sf::RenderTarget& target,
                   const sf::Vector2f& center,
                   float radius,
                   const sf::Color& color) {
    sf::CircleShape ghost(radius);
    ghost.setOrigin(radius, radius);
    ghost.setPosition(center);
    ghost.setFillColor(sf::Color(color.r, color.g, color.b, 18));
    ghost.setOutlineThickness(1.6f);
    ghost.setOutlineColor(color);
    target.draw(ghost);

    sf::CircleShape centerDot(2.f);
    centerDot.setOrigin(2.f, 2.f);
    centerDot.setPosition(center);
    centerDot.setFillColor(color);
    target.draw(centerDot);
}

void drawPredictedPath(sf::RenderTarget& target,
                       const sf::Vector2f& start,
                       const sf::Vector2f& direction,
                       float radius,
                       const sf::FloatRect& bounds,
                       const std::vector<Ball>& balls,
                       int ignoredBallNumber,
                       const sf::Color& color) {
    if (length(direction) <= EPSILON) return;

    const RayHit nextHit = findFirstHit(start, normalized(direction), bounds,
                                        radius, balls, ignoredBallNumber);
    const sf::Vector2f end = nextHit.center;
    drawArrowLine(target, start, end, color);

    if (nextHit.ball) {
        const sf::Vector2f normal = normalized(nextHit.ball->getPosition() - end);
        const sf::Vector2f contact = nextHit.ball->getPosition() -
                                     normal * nextHit.ball->getRadius();
        drawImpactMarker(target, contact, color);
    } else {
        drawImpactMarker(target, end, color);
    }
}
}

CueStick::CueStick()
    : direction_(1.f, 0.f), power_(5.f) {
}

void CueStick::aimAt(const sf::Vector2f& mouse,
                     const sf::Vector2f& cue) {
    const sf::Vector2f candidate = mouse - cue;
    if (length(candidate) > EPSILON) direction_ = normalized(candidate);
}

void CueStick::setPower(float power) {
    power_ = std::max(0.f, std::min(100.f, power));
}

void CueStick::adjustPower(float amount) {
    setPower(power_ + amount);
}

void CueStick::draw(sf::RenderTarget& target,
                    const sf::Vector2f& cue,
                    float radius) const {
	const float pullDistance = (power_ / 100.f) * 100.f;
	const float startOffset = radius + 17.f + pullDistance;
	const float stickLength = 315.f;
    const sf::Vector2f start = cue - direction_ * startOffset;
    const sf::Vector2f end = cue - direction_ * (startOffset + stickLength);
    const sf::Vector2f delta = end - start;

    sf::RectangleShape stick(sf::Vector2f(length(delta), 6.f));
    stick.setOrigin(0.f, 3.f);
    stick.setPosition(start);
    stick.setRotation(std::atan2(delta.y, delta.x) * 180.f / PI);
    stick.setFillColor(sf::Color(218, 165, 85));
    stick.setOutlineThickness(1.f);
    stick.setOutlineColor(sf::Color(83, 49, 27));
    target.draw(stick);

    sf::CircleShape tip(3.5f);
    tip.setOrigin(3.5f, 3.5f);
    tip.setPosition(start);
    tip.setFillColor(sf::Color(115, 190, 210));
    target.draw(tip);
}

void CueStick::drawAimGuide(sf::RenderTarget& target,
                            const sf::Vector2f& cue,
                            float radius,
                            const sf::FloatRect& bounds,
                            const std::vector<Ball>& balls) const {
    const sf::Vector2f direction = normalized(direction_);
    if (length(direction) <= EPSILON) return;

    const RayHit firstHit = findFirstHit(cue, direction, bounds, radius,
                                         balls, 0);
    const sf::Vector2f guideStart = cue + direction * (radius + 2.f);

    if (firstHit.ball) {
        const Ball& objectBall = *firstHit.ball;
        const sf::Vector2f normal = normalized(
            objectBall.getPosition() - firstHit.center);
        const sf::Vector2f contactPoint = objectBall.getPosition() -
            normal * objectBall.getRadius();

        drawDashedLine(target, guideStart, firstHit.center,
                       sf::Color(245, 247, 235, 235), 12.f, 5.f);

        drawGhostBall(target, firstHit.center, radius,
                      sf::Color(255, 218, 135, 220));
        drawImpactMarker(target, contactPoint);

    } else {
        drawDashedLine(target, guideStart, firstHit.center,
                       sf::Color(245, 247, 235, 235), 12.f, 5.f);
        drawGhostBall(target, firstHit.center, radius,
                      sf::Color(255, 218, 135, 210));
        drawImpactMarker(target, firstHit.center);

		const float restitution = 0.82f;
		const float normalSpeed = dot(direction, firstHit.wallNormal);
    }
}

const sf::Vector2f& CueStick::getDirection() const {
    return direction_;
}

float CueStick::getPower() const {
    return power_;
}
