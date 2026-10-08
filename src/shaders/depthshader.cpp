#include "depthshader.h"

#include "../core/utils.h"

DepthShader::DepthShader() :
    color(Vector3D(1, 0, 0))
{ }

DepthShader::DepthShader(Vector3D hitColor_, double maxDist_, Vector3D bgColor_) :
    Shader(bgColor_), maxDist(maxDist_), color(hitColor_)
{ }

Vector3D DepthShader::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{
    //(FILL..)

    Intersection its;
    //Even though this is an empty class, it will be modified within getClosestIntersection()

    if (Utils::getClosestIntersection(r, objList, its)) {
        Vector3D intersection_pos = its.itsPoint; // Get intersection point
        Vector3D camera_origin = r.o; // The camera is the origin of the ray

        float distance = (r.o - intersection_pos).length(); //Normalize

        Vector3D final_col = color * (1.0 - distance / 10.0);
        return final_col; //The further the color the less intense it will be
    }

    return Vector3D(0.0, 0.0, 0.0); //Black background for non-object areas


    // WHITTED SHADER  ---------------------------------------
    // 4.5.1

}

