#include "whittedintegrator.h"

#include "../core/utils.h"

WhittedIntegrator::WhittedIntegrator() {
    ambient = 0.0;
}

WhittedIntegrator::WhittedIntegrator(double ambient_, Vector3D bgColor_) :
    Shader(bgColor_), ambient(ambient_)
{ }

Vector3D WhittedIntegrator::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{

    Intersection its;
    Vector3D DirIl;

    if (Utils::getClosestIntersection(r, objList, its)) {

        Vector3D dif = its.shape->getMaterial().getDiffuseReflectance();

        DirIl = dif*ambient;

        for(int s = 0; s < lsList.size(); s++) {

            //Constants
            Vector3D n = its.normal; //normal
            Vector3D wi = (lsList.at(s)->sampleLightPosition() - its.itsPoint).normalized(); //vector from intersection point to lightsource
            Vector3D i = lsList.at(s)->getIntensity(); //Ls intensity
            Vector3D wo = (r.o - its.itsPoint).normalized(); //vector: origin to intersectionpoint
            
            

            DirIl += i * its.shape->getMaterial().getReflectance(n, wo, wi) * dot(wi, n);

        }
        
        return DirIl;

    }


    else{
        return Vector3D(0.0, 0.0, 0.0); //Black background for non-object areas
    }
}

