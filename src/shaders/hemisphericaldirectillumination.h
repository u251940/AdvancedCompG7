#ifndef HEMISPHERICALDIRECTSHADER_H
#define HEMISPHERICALDIRECTSHADER_H

#include "shader.h"

class HemisphericalDirectShader : public Shader
{
public:
    HemisphericalDirectShader();
    HemisphericalDirectShader(Vector3D hitColor, Vector3D bgColor_);

    virtual Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    int spp;
    Vector3D hitColor;
};

#endif // INTERSECTIONSHADER_H
