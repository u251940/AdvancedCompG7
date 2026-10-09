#include "normalshader.h"
#include "../core/utils.h"

NormalShader::NormalShader() :
    hitColor(Vector3D(1, 1, 1))
{ }

NormalShader::NormalShader(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{ }

Vector3D NormalShader::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{
    Intersection its;
        
    if(Utils::getClosestIntersection(r, objList, its)){

        Vector3D normal = its.normal;   //Stores normal

        return Vector3D(0.5*(normal + hitColor));
    }

    else{
        return bgColor;
    }
}
