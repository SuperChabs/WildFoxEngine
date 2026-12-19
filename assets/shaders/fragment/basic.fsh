#version 460 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in mat3 TBN;

#define MAX_LIGHTS 10

// material
struct Material {
    sampler2D texture_diffuse1;
    sampler2D texture_normal1;
    sampler2D texture_specular1;
    sampler2D texture_height1;
    vec3 color;
};

uniform Material material;
uniform bool useColor;
uniform bool useNormal;
uniform bool useHeight;
uniform vec2 tiling;

uniform float heightScale = 0.05;
uniform float parallaxMinLayers = 8.0;
uniform float parallaxMaxLayers = 32.0;

// light
struct Light {
    vec3 direction; float constant;

    vec3 ambient;   float linear;
    vec3 diffuse;   float quadratic;
    vec3 specular;  float farPlane;

    vec3 position;
    int _pad;

    float innerCutoff;
    float outerCutoff;

    int shadowIndex;
    int type; // 0 = directional, 1 = point, 2 = spot

};

layout(std140, binding = 0) uniform LightBlock {
    Light lights[MAX_LIGHTS];
    int   numLights;
};

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

// shadows
uniform sampler2DArrayShadow shadowMapArray;
uniform mat4 lightSpaceMatrices[8];
uniform bool shadowsEnabled;
uniform samplerCubeArray shadowCubeArray;

// settings
uniform float shininess = 32.0;

// texture
vec4 SampleDiffuse(vec2 uv) {
    if (useColor)
        return vec4(material.color, 1.0);

    return texture(material.texture_diffuse1, uv);
}

vec3 SampleNormal(vec2 uv) {
    if (useColor)
        return vec3(0.5, 0.5, 1.0);

    return texture(material.texture_normal1, uv).rgb;
}

vec3 SampleSpecular(vec2 uv) {
    if (useColor)
        return vec3(0.3);

    return texture(material.texture_specular1, uv).rgb;
}

float SampleHeight(vec2 uv, vec2 dx, vec2 dy) {
    return textureGrad(material.texture_height1, uv, dx, dy).r;
}

vec2 ParallaxOcclusionMapping(vec2 uv, vec3 viewDirTS, vec2 dx, vec2 dy) {
    float numLayers = mix(parallaxMaxLayers, parallaxMinLayers,
            clamp(abs(viewDirTS.z), 0.0, 1.0));
    float layerDepth = 1.0 / numLayers;

    vec2 P = vec2(viewDirTS.x, -viewDirTS.y) / max(viewDirTS.z, 0.2) * heightScale;
    vec2 deltaUV = P / numLayers;

    vec2  currentUV    = uv;
    float currentLayer = 0.0;
    float currentDepth = 1.0 - SampleHeight(currentUV, dx, dy);

    for (int i = 0; i < 64; i++)
    {
        if (currentLayer >= currentDepth) break;
        currentUV    -= deltaUV;
        currentDepth  = 1.0 - SampleHeight(currentUV, dx, dy);
        currentLayer += layerDepth;
    }

    vec2  prevUV    = currentUV + deltaUV;
    float afterDist  = currentDepth - currentLayer;
    float beforeDist = (1.0 - SampleHeight(prevUV, dx, dy)) - (currentLayer - layerDepth);
    float weight = afterDist / (afterDist - beforeDist);

    return mix(currentUV, prevUV, clamp(weight, 0.0, 1.0));
}

// shadow
float ShadowCalculation(vec3 normal, vec3 lightDir, int index)
{
    // Invalid shadow index means no shadow for this light
    if (index < 0 || index >= MAX_LIGHTS)
        return 0.0;

    vec4 fragPosLightSpace = lightSpaceMatrices[index] * vec4(FragPos, 1.0);

    if (fragPosLightSpace.w <= 0.0)
        return 0.0;

    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    if (projCoords.z > 1.0)
        return 0.0;

    if (projCoords.x < 0.0 || projCoords.x > 1.0 ||
        projCoords.y < 0.0 || projCoords.y > 1.0)
        return 0.0;

    float currentDepth = projCoords.z;

    float cosTheta = max(dot(normal, lightDir), 0.0);
    float bias = max(0.005 * (1.0 - cosTheta), 0.0005);

    float shadow = 0.0;
    vec2 texelSize = vec2(1.0) / vec2(textureSize(shadowMapArray, 0).xy);
    for (int x = -1; x <= 1; x++){
        for(int y = -1; y <= 1; y++){
            vec2 offset = vec2(x, y) * texelSize;
            shadow += 1.0 - texture(shadowMapArray,
                vec4(projCoords.xy + offset, float(index), projCoords.z - bias));
        }
    }

    return shadow / 9.0;
}

const vec3 sampleOffsetDirections[20] = vec3[](
        vec3( 1,  1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1,  1,  1),
        vec3( 1,  1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1,  1, -1),
        vec3( 1,  1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1,  1,  0),
        vec3( 1,  0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1,  0, -1),
        vec3( 0,  1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0,  1, -1)
);

float ShadowCalculationPoint(vec3 fragPos, vec3 lightPos, vec3 normal, int cubeIndex, float farPlane)
{
    if (cubeIndex < 0) return 0.0;

    vec3 fragToLight = fragPos - lightPos;
    float currentDepth = length(fragToLight);

    vec3 lightDir = normalize(-fragToLight);
    float cosTheta = max(dot(normal, lightDir), 0.0);

    float bias = max(0.05 * (1.0 - cosTheta), 0.005);

    float shadow = 0.0;
    float diskRadius = (1.0 + length(cameraPos - fragPos) / farPlane) / 25.0;
    int samples = 20;

    for (int s = 0; s < samples; s++) {
        // vec4 = (direction.xyz, arrayIndex)
        float closestDepth = texture(shadowCubeArray,
                                     vec4(fragToLight + sampleOffsetDirections[s] * diskRadius, float(cubeIndex))).r;
        closestDepth *= farPlane;

        if (currentDepth - bias > closestDepth)
        shadow += 1.0;
    }

    return shadow / float(samples);
}

float Specular(vec3 normal, vec3 lightDir, vec3 viewDir, float diff)
{
    if (diff <= 0.0) return 0.0;
    vec3 halfwayDir = normalize(lightDir + viewDir);
    return pow(max(dot(normal, halfwayDir), 0.0), shininess);
}

// lighting
vec3 CalcDirectional(Light light, vec3 normal, vec3 viewDir, vec3 diffuseTex, vec3 specularTex, float shadow)
{
    vec3 lightDir = normalize(-light.direction);

    float diff = max(dot(normal, lightDir), 0.0);

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = Specular(normal, lightDir, viewDir, diff);

    vec3 ambient  = light.ambient  * diffuseTex;
    vec3 diffuse  = light.diffuse  * diff * diffuseTex;
    vec3 specular = light.specular * spec * specularTex;

    float lit = 1.0 - shadow;
    return ambient + lit * (diffuse + specular);
}

vec3 CalcPoint(Light light, vec3 normal, vec3 viewDir, vec3 diffuseTex, vec3 specularTex, float shadow)
{
    vec3 lightDir = normalize(light.position - FragPos);

    float diff = max(dot(normal, lightDir), 0.0);

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = Specular(normal, lightDir, viewDir, diff);

    float dist = length(light.position - FragPos);
    float attenuation = 1.0 / (light.constant +
                              light.linear * dist +
                              light.quadratic * dist * dist);

    vec3 ambient  = light.ambient  * diffuseTex * attenuation;
    vec3 diffuse  = light.diffuse  * diff * diffuseTex * attenuation;
    vec3 specular = light.specular * spec * specularTex * attenuation;

    float lit = 1.0 - shadow;
    return ambient + lit * (diffuse + specular);
    //return ambient + diffuse + specular;
}

vec3 CalcSpot(Light light, vec3 normal, vec3 viewDir, vec3 diffuseTex, vec3 specularTex, float shadow)
{
    vec3 lightDir = normalize(light.position - FragPos);

    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.innerCutoff - light.outerCutoff;
    float intensity = clamp((theta - light.outerCutoff) / epsilon, 0.0, 1.0);

    if (intensity <= 0.0)
        return vec3(0.0);

    float diff = max(dot(normal, lightDir), 0.0);

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = Specular(normal, lightDir, viewDir, diff);

    float dist = length(light.position - FragPos);
    float attenuation = 1.0 / (light.constant +
                              light.linear * dist +
                              light.quadratic * dist * dist);

    vec3 ambient  = light.ambient  * diffuseTex * attenuation;
    vec3 diffuse  = light.diffuse  * diff * diffuseTex * attenuation * intensity;
    vec3 specular = light.specular * spec * specularTex * attenuation * intensity;

    float lit = 1.0 - shadow;
    return ambient + lit * (diffuse + specular);
}

// main
void main() {
    vec3 geoNormal = normalize(Normal);
    vec3 norm = geoNormal;

    vec3 viewDir = normalize(cameraPos - FragPos);

    vec2 uv = TexCoords * tiling;
    vec2 dx = dFdx(uv);
    vec2 dy = dFdy(uv);

    vec3 viewDirTS = vec3(0.0);
    if (useHeight && !useColor)
    {
        mat3 TBNn = mat3(normalize(TBN[0]), normalize(TBN[1]), normalize(TBN[2]));
        viewDirTS = normalize(transpose(TBNn) * viewDir);

        uv = ParallaxOcclusionMapping(uv, viewDirTS, dx, dy);
    }

    if (useNormal) {
        vec3 n = SampleNormal(uv) * 2.0 - 1.0;
        norm = normalize(TBN * n);
    }

    vec4 diffuseTex = SampleDiffuse(uv);
    vec3 specularTex = SampleSpecular(uv);


    vec3 result = vec3(0.0);

    for (int i = 0; i < numLights; ++i)
    {
        int type = lights[i].type;

        if (type == 0)
        {
            float shadow = 0.0;
            if (shadowsEnabled)
            shadow = ShadowCalculation(geoNormal, normalize(-lights[i].direction), lights[i].shadowIndex);

            result += CalcDirectional(lights[i], norm, viewDir, diffuseTex.rgb, specularTex, shadow);
        }
        else if (type == 1)
        {
            float shadow = 0.0;
            if (shadowsEnabled && lights[i].shadowIndex >= 0)
            shadow = ShadowCalculationPoint(FragPos, lights[i].position, geoNormal, lights[i].shadowIndex,
                    lights[i].farPlane);

            result += CalcPoint(lights[i], norm, viewDir, diffuseTex.rgb, specularTex, shadow);
        }
        else if (type == 2)
        {
            float shadow = 0.0;
            if (shadowsEnabled)
            shadow = ShadowCalculation(geoNormal, normalize(lights[i].position - FragPos), lights[i].shadowIndex);

            result += CalcSpot(lights[i], norm, viewDir, diffuseTex.rgb, specularTex, shadow);
        }
    }

    if (numLights == 0)
        result = diffuseTex.rgb * 0.3;

    FragColor = vec4(result, diffuseTex.a);
    // FragColor = vec4(vec3(1.0 - SampleHeight(uv, dx, dy)), 1.0);
    // FragColor = vec4(vec3(viewDirTS * 0.5 + 0.5), 1.0);
}