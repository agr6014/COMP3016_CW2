#pragma once

class Planet {
public:
	Planet(float radius, float radius_of_orbit, float speed, float angle) : radius(radius), radius_of_orbit(radius_of_orbit), speed(speed), angle(angle), x(0.0f), y(0.0f), z(0.0f) {
	
	}

	void update(float deltaTime) {
		angle += speed * deltaTime;
	}
	// update function that will change the planet's angle

	float get_radius()  { 
		return radius; 
	}

	float get_radius_of_orbit() { 
		return radius_of_orbit; 
	}

	float get_speed() { 
		return speed;
	}

	float get_angle() { 
		return angle; 
	}
	// these are the getters needed for each planet
	// now its time for the setter

	void set_position(float x_new, float y_new, float z_new) {
		x = x_new;
		y = y_new;
		z = z_new;
	}
	// this sets the position of a planet

	float get_x() {
		return x;
	}

	float get_y() {
		return y;
	}

	float get_z() {
		return z;
	}


private:
	float radius;
	float radius_of_orbit;
	float speed;
	float angle;
	float x;
	float y;
	float z;

};