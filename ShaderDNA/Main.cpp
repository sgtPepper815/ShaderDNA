
#include "Renderer.h"

#include <exception>
#include <iostream>

int main()
{
    Renderer mRenderer;

    try
    {
        mRenderer.init();
        mRenderer.run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Fatal error: " << error.what() << std::endl;
        mRenderer.cleanup();
        return 1;
    }

    mRenderer.cleanup();
    return 0;
}
