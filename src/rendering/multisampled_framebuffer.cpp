#include "rendering/multisampled_framebuffer.h"

#include <stdexcept>

#include <rlgl.h>

#include "rendering/constants.h"

namespace ethyn
{
    namespace
    {
        // OpenGL values and functions that rlgl does not expose, all part of OpenGL 3.3.
        constexpr unsigned int glRenderbuffer   = 0x8D41;
        constexpr unsigned int glRgba8          = 0x8058;
        constexpr unsigned int glDepth24        = 0x81A6;
        constexpr int          glColorBufferBit = 0x4000;

        template <class Function>
        Function* openGlFunction(const char* name)
        {
            return reinterpret_cast<Function*>(rlGetProcAddress(name));
        }

        unsigned int createBuffer(unsigned int format, int width, int height)
        {
            static const auto generate = openGlFunction<void(int, unsigned int*)>("glGenRenderbuffers");
            static const auto bind     = openGlFunction<void(unsigned int, unsigned int)>("glBindRenderbuffer");
            static const auto allocate = openGlFunction<void(unsigned int, int, unsigned int, int, int)>("glRenderbufferStorageMultisample");

            unsigned int buffer = 0;
            generate(1, &buffer);
            bind(glRenderbuffer, buffer);
            allocate(glRenderbuffer, samplesPerPixel, format, width, height);
            bind(glRenderbuffer, 0);
            return buffer;
        }

        void deleteBuffer(unsigned int buffer)
        {
            static const auto destroy = openGlFunction<void(int, const unsigned int*)>("glDeleteRenderbuffers");
            destroy(1, &buffer);
        }
    }

    MultisampledFramebuffer::MultisampledFramebuffer(int width, int height)
        : colorBuffer_(createBuffer(glRgba8, width, height))
    {
        target_.id = rlLoadFramebuffer();
        target_.texture.width  = width;
        target_.texture.height = height;
        target_.depth.id = createBuffer(glDepth24, width, height);

        rlFramebufferAttach(target_.id, colorBuffer_, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_RENDERBUFFER, 0);
        rlFramebufferAttach(target_.id, target_.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_RENDERBUFFER, 0);

        if (!rlFramebufferComplete(target_.id))
            throw std::runtime_error("ethyn::Render: failed to create the antialiasing framebuffer");
    }

    MultisampledFramebuffer::~MultisampledFramebuffer()
    {
        if (!IsWindowReady()) return;   // closing the window already freed it

        rlUnloadFramebuffer(target_.id);   // Also deletes its depth buffer
        deleteBuffer(colorBuffer_);
    }

    void MultisampledFramebuffer::resolveInto(const RenderTexture2D& destination) const
    {
        const int width  = target_.texture.width;
        const int height = target_.texture.height;

        rlBindFramebuffer(RL_READ_FRAMEBUFFER, target_.id);
        rlBindFramebuffer(RL_DRAW_FRAMEBUFFER, destination.id);
        rlBlitFramebuffer(0, 0, width, height, 0, 0, width, height, glColorBufferBit);
        rlDisableFramebuffer();
    }
}
