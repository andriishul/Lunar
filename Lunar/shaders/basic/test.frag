#version 450 core
#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require
out vec4 FragColor;

struct Material
{
    vec4 baseColorFactor;
    vec3 emissiveFactor;

    float roughness;
    float metallic;
    float normalScale;
    float occlusionStrength;

    int alphaMode;
    float alphaCutoff;
    int doubleSided;

    uint64_t baseColor;
    uint64_t normal;
    uint64_t metallicRoughness;
    uint64_t occlusion;
    uint64_t emissive;
};

layout(std430, binding = 1) buffer MaterialData
{
    Material materials[];
};


struct Light
{
    vec3 position;
    float intensity;
    vec3 color;
};

in VS_OUT
{
    vec3 WorldPos, CameraPos;
    vec2 TexCoord;
    vec3 N;
    vec3 V;
} fs_in;

flat in int vMaterialID;

void main()
{
    if(vMaterialID >= 0) 
    {
        Material m = materials[vMaterialID];

        vec4 baseColor = m.baseColorFactor;
        if (m.baseColor != 0)
            baseColor *= texture(sampler2D(m.baseColor), fs_in.TexCoord);

        FragColor = baseColor;
    }
    else
    {
        FragColor = vec4(fs_in.N, 1.0);
    }
}