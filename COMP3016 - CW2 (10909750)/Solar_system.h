#pragma once

#include "Planet.h"
#include <cmath>
// This will allow me to use maths functions 

class Solar_system {
public:
	Solar_system() : sun(0.5f, 0.0f, 0.0f, 0.0f), mercury(0.2f, 1.0f, 2.5f, 0.0f), venus(0.2f, 2.0f, 2.0f, 0.0f), earth(0.2f, 3.0f, 1.0f, 0.0f), moon(0.09f, 0.5f, 2.0f, 0.0f) {
		// this should initialize the planets (fingers crossed)
	}

	void update(float deltaTime) {
		mercury.update(deltaTime);
		// time for more planets

		float x_for_mercury = mercury.get_radius_of_orbit() * cos(mercury.get_angle());
		float z_for_mercury = mercury.get_radius_of_orbit() * sin(mercury.get_angle());

		mercury.set_position(x_for_mercury, 0.0f, z_for_mercury);

		venus.update(deltaTime);

		float x_for_venus = venus.get_radius_of_orbit() * cos(venus.get_angle());
		float z_for_venus = venus.get_radius_of_orbit() * sin(venus.get_angle());

		venus.set_position(x_for_venus, 0.0f, z_for_venus);
		// that should do the extra planets


		earth.update(deltaTime);
		// lets start with doing earth, since the sun wont orbit
		// now im adding more planets so this is the third that is done

		float x_for_earth = earth.get_radius_of_orbit() * cos(earth.get_angle());
		float z_for_earth = earth.get_radius_of_orbit() * sin(earth.get_angle());

		earth.set_position(x_for_earth, 0.0f, z_for_earth);

		moon.update(deltaTime);
		// now its time for the moon
		// it orbits the earth, so i need to factor it into the equations

		float x_for_moon = earth.get_x() + moon.get_radius_of_orbit() * cos(moon.get_angle());
		float z_for_moon = earth.get_z() + moon.get_radius_of_orbit() * sin(moon.get_angle());

		moon.set_position(x_for_moon, 0.0f, z_for_moon);
		// this should now update the positions for both the earth and moon
		// I will test this after i render it
		// I wanted to work on the logic before rendering because then i know where to debug


	}

	Planet& get_sun() {
		return sun;
	}

	Planet& get_earth() {
		return earth;
	}

	Planet& get_moon() {
		return moon;
	}

	Planet& get_mercury() {
		return mercury;
	}

	Planet& get_venus() {
		return venus;
	}


	// this should conclude the getters for each planet

private:
	Planet sun;
	Planet earth;
	Planet moon;
	Planet mercury;
	Planet venus;

};
