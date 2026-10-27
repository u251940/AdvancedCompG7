#ifndef NEESHADER
#define NEESHADER

#include "shader.h"

#include <cmath>
#include <iostream>


class NEEShader : public Shader
{
public:
    NEEShader();
    NEEShader(Vector3D bgColor_, double ambient_, int max_depth_, int spp);



    Vector3D computeRadiance(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lslist) const;

    Vector3D ReflectedRadiance(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lslist) const;

    Vector3D DirectRadiance(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lslist) const;

    Vector3D IndirectRadiance(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lslist) const;

    Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lslist) const;

private:
    int spp;
    double ambient;
    int max_depth;
};

#endif // PATHTRACER
