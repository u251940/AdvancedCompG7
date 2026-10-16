#include "hemisphericaldirectillumination.h"
#include "../core/utils.h"

HemisphericalDirectShader::HemisphericalDirectShader() :
    hitColor(Vector3D(1, 0, 0))
{
}

HemisphericalDirectShader::HemisphericalDirectShader(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{
}

Vector3D HemisphericalDirectShader::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const
{
    Intersection its;
    if (Utils::getClosestIntersection(r, objList, its)) {
        for (int n = 0; n < spp; n++) { //For all the samples in a single pixel
            ;
        }
    }


    return bgColor;
}
