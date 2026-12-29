#pragma once
// this file is intended to handle camera controls

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
	Camera() {
		position = glm::vec3(0.0f, 5.0f, 10.0f);
		forward = glm::vec3(0.0f, -5.0f, -10.0f);
		vertical = glm::vec3(0.0f, 1.0f, 0.0f);

		speed = 0.5f;
		// this variable started at 3.0f, then went to 1.0f because it felt too quick, and now im trying 0.5f
		// this speed feels good
	}
	// this will help set the initial position of the camera away from the sun and how quickly you can move the camera

	void update(GLFWwindow* window, float deltaTime) {
		float move = speed * deltaTime;
		// delta time is the standard, so i implemented it 

		glm::vec3 horizontal = glm::cross(forward, vertical);
		// this will let me sort out horizontal movement
		// now its time for key inputs (if statement time)

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
			position += forward * move;
		}

		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
			position -= horizontal * move;
		}

		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
			position -= forward * move;
		}

		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			position += horizontal * move;
		}
		// these if statements handle WASD movement and i will add some to allow for vertical movement

		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
			position += vertical * move;
		}

		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
			position -= vertical * move;
		}
		// now i have doen the up and down, so i will need to test it shortly after adding into the .cpp file



	}

	glm::mat4 get_camera_matrix() {
		return glm::lookAt(position, position + forward, vertical);
	}


private:
	glm::vec3 position;
	glm::vec3 forward;
	glm::vec3 vertical;

	float speed;


};