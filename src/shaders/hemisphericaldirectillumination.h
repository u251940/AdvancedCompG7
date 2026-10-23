#ifndef HEMISPHERICALDIR
#define HEMISPHERICALDIR

#include "shader.h"

#include <cmath>
#include <iostream>


class HemisphericalDirect : public Shader
{
public:
    HemisphericalDirect();
    HemisphericalDirect(double ambient_,  Vector3D bgColor_);

    Vector3D computeColor(const Ray &r,
                             const std::vector<Shape*> &objList,
                             const std::vector<LightSource*> &lsList) const;

    bool hasTransmission(const Ray &r);

    Vector3D randomDir();

private:
    int spp;
};

#endif // HEMISPHERICALDIR
