#ifndef COMPONENTS
#define COMPONENTS

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/System/Vector2.hpp>

typedef sf::Vector2f	V2;
typedef sf::CircleShape CS;
class CTransform {
  public:
	V2	  pos	= {0.0, 0.0};
	V2	  vel	= {0.0, 0.0};
	float angle = 0;

	CTransform(const V2& nPos, const V2& nVel, float nAngle)
		: pos(nPos), vel(nVel), angle(nAngle) {}
};

class CShape {
  public:
	CS circle;

	CShape(float radius, int points, const sf::Color& fill,
		   const sf::Color& outline, float thickness)
		: circle(radius, points) {
		circle.setFillColor(fill);
		circle.setOutlineColor(outline);
		circle.setOutlineThickness(thickness);
		circle.setOrigin({radius, radius});
	}
};

class CCollision {
  public:
	float radius = 0;
	CCollision(float nRadius) : radius(nRadius) {}
};

class CScore {
  public:
	int score = 0;
	CScore(int nScore) : score(nScore) {}
};

class CLifeSpan {
  public:
	int remaining = 0;
	int total	  = 0;
	CLifeSpan(int nTotal) : remaining(nTotal), total(nTotal) {}
};

class CInput {
  public:
	bool up	   = false;
	bool left  = false;
	bool right = false;
	bool down  = false;
	bool shoot = false;

	CInput() {}
};

#endif
