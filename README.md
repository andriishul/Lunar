Lunar is a high-performance 3D renderer built on OpenGL 4.5, implemented to minimize CPU–GPU workload as much as possible.

**1. Graphics**
**Multi-Draw Batching:** Uses `glMultiDrawElementsBaseVertex` and `glMultiDrawArrays`, combined with `gl_DrawIDARB`, to draw multiple of unique meshes in a single GPU command.

**Global Data Pulling:** Instead of using uniforms per object, the shader “pulls” instance, material, and bone data from global SSBOs using IDs.

**Bindless Textures:** Implements bindless textures to avoid the overhead associated with traditional texture binding.

**Dynamic SSBO Management:** Implements automatic buffer resizing, allowing the SSBO implementation to function similarly to `std::vector`.

**2. Key Features Implemented**
**Modern OpenGL Pipeline:** Fully utilizes DSA for nearly all resources, including textures, buffers, and framebuffers.

**Skeletal Animation:** Features real-time vertex skinning performed via a global bone SSBO.

**Framebuffer:** Implements a clean and flexible framebuffer wrapper that supports attached textures and renderbuffers. The current renderer uses an 8x MSAA framebuffer.

**Asset Management:** Includes a custom GLB importer that parses geometry, materials, and hierarchies into GPU-friendly structures.

**Resource Management:** A cached container system for buffers, shaders, and textures.

**3. Libraries Used**

* glad: OpenGL 4.5 core loader
* glfw: Windowing and input management
* nlohmann_json: GLB JSON (glTF) parsing
* stb_image: Texture loading and processing
* Custom math library: Uses column-major convention for GLSL and OpenGL integration

**4. Current Limitations & TODO**
**GLB/GLTF Extensions:** The current importer only supports the core glTF 2.0 specification; extensions for complex materials and models are not yet supported.

**Animation Interpolation:** While the importer parses `CUBICSPLINE` data, the renderer currently implements only linear interpolation.

**Tangent Generation:** MikkTSpace.

**Shading Features:** PBR, shadow mapping, and cleaner shader management and code.

![Lunar renderer viewport demonstration](clips/sample1.gif)
