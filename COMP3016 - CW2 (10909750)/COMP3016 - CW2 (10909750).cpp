
#include <iostream>
#include "Window.h"

int main()
{
    Window window;
    while (!window.should_close())
    {
		glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
        // this should set the screen to green

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		window.swap_buffers();
        window.poll_events();
    }
    return 0;
}


