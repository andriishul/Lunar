#version 450 core
#extension GL_ARB_shader_draw_parameters : require

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in vec4 aTangent;
layout(location = 4) in ivec4 aJoints;
layout(location = 5) in vec4 aWeights;

uniform int u_instanceBase;

struct MeshInstance
{
    mat4 modelMatrix;

    int materialIndex;
    int boneOffset;
};

layout(std430, binding = 0) buffer SceneData
{
    MeshInstance instances[];
};

layout(std430, binding = 2) buffer BoneData
{
    mat4 bones[];
};

layout(std140, binding = 0) uniform CameraBuffer
{
    mat4 view;
    mat4 projection;
};

flat out int vMaterialID;

out VS_OUT
{
    vec3 WorldPos, CameraPos;
    vec2 TexCoord;
    vec3 N, V;
} vs_out;

bool invalid_check(mat4 m)
{
    // bottom-right of affine transform should be 1
    return m[3][3] == 0.0; 
}
void main()
{
    int instID = u_instanceBase + gl_DrawIDARB;

    MeshInstance inst = instances[instID];
   
    bool hasSkin = (inst.boneOffset >= 0);

    mat4 skin = mat4(1.0);

    if (hasSkin)
    {
        int base = inst.boneOffset;

        skin =
            bones[base + aJoints.x] * aWeights.x +
            bones[base + aJoints.y] * aWeights.y +
            bones[base + aJoints.z] * aWeights.z +
            bones[base + aJoints.w] * aWeights.w;

        if(invalid_check(skin)) skin = mat4(1.0);
    }

    mat4 modelSkin = inst.modelMatrix * skin;

    vec4 worldPos = modelSkin * vec4(aPos, 1.0);
    gl_Position = projection * view * worldPos;
    
    vMaterialID = inst.materialIndex;
    
    mat3 normalMat = transpose(inverse(mat3(modelSkin)));
    
    mat4 invView = inverse(view);
    vec3 cameraPos = invView[3].xyz; 

    vs_out.TexCoord = aTexCoord;
    vs_out.N = normalize(normalMat * aNormal); 
    vs_out.V = normalize(cameraPos - worldPos.xyz);
    vs_out.WorldPos = worldPos.xyz;
    vs_out.CameraPos = cameraPos;
}
