#ifndef AREADIR
#define AREADIR

#include "shader.h"

#include <cmath>
#include <iostream>


class AreaDirect : public Shader
{
public:
    AreaDirect();
    AreaDirect(Vector3D bgColor_, int spp, double ambient);

    Vector3D computeColor(const Ray &r,
                             const std::vector<Shape*> &objList,
                             const std::vector<LightSource*> &lslist) const;

    bool hasTransmission(const Ray &r);

private:
    int spp;
    double ambient;
};

#endif // AREADIR
