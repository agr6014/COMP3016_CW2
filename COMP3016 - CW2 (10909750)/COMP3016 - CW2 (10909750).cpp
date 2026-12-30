
#include <iostream>
#include "Window.h"
#include "Solar_system.h"
#include "Render.h"
#include "Shader.h"
#include "Camera.h"
#include "Texture.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

int main()
{
    Window window;
	Solar_system solar_system;
	Render render;
	Shader shader("Planet_pos.txt", "Planet_colour.txt");
    Camera camera;
    Texture sun_texture("cool_sun.ppm");
    Texture earth_texture("earth.ppm");

    render.create_sphere();

    float frame_last = 0.0f;

    while (!window.should_close())
    {
        float frame_current = glfwGetTime();
        float deltaTime = frame_current - frame_last;

        frame_last = frame_current;

        camera.update(window.get_window(), deltaTime);

        solar_system.update(deltaTime);


		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        // this should set the screen to black

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1000.0f / 800.0f, 0.1f, 100.0f);
       // glm::mat4 camera_view = glm::lookAt(glm::vec3(0.0f, 4.0f, 6.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 2.0f, 0.0f));
       // i thought it would be better to comment out the line instead of deleting it just in case

        glm::mat4 camera_view = camera.get_camera_matrix();

        render.draw_planet(solar_system.get_sun(), glm::vec3(1.0f, 1.0f, 0.0f), shader, camera_view, projection, &sun_texture);
        render.draw_planet(solar_system.get_mercury(), glm::vec3(0.4f, 0.4f, 0.4f), shader, camera_view, projection);
        render.draw_planet(solar_system.get_venus(), glm::vec3(0.7f, 0.8f, 0.3f), shader, camera_view, projection);
        render.draw_planet(solar_system.get_earth(), glm::vec3(0.0f, 0.0f, 1.0f), shader, camera_view, projection, &earth_texture);
        render.draw_planet(solar_system.get_moon(), glm::vec3(0.4f, 0.4f, 0.4f), shader, camera_view, projection);

		window.swap_buffers();
        window.poll_events();
    }
    return 0;
}


