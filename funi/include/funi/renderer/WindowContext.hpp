#pragma once

#include <glad/gl.h>
#include <string>

class WindowContext {
public:
    virtual ~WindowContext() = default;

    virtual bool initialize(int width, int height,
                            const std::string& title, GLADloadfunc& loadFunc) = 0;

    virtual void shutdown() = 0;

    virtual bool shouldClose() const = 0;
    virtual void pollEvents() = 0;
    virtual void swapBuffers() = 0;

    virtual void getFramebufferSize(int& width,
                                    int& height) const = 0;

    virtual void makeCurrent() = 0;

    virtual void setInputCallbacks() = 0;

    virtual void* getNativeHandle() const = 0;
};
