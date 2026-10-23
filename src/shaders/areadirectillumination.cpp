#include "areadirectillumination.h"
#include "../core/utils.h"

AreaDirect::AreaDirect():
    spp(30)
{}

AreaDirect::AreaDirect(Vector3D bgColor_, int spp_): 
    Shader(bgColor_), spp(spp_)
{}

Vector3D AreaDirect::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lslist) const{

    Intersection its;
    Vector3D L_dir = Vector3D(0.0);

    if(Utils::getClosestIntersection(r, objList, its)) {

        if(its.shape->getMaterial().isEmissive()) {

            return its.shape->getMaterial().getEmissiveRadiance();
            
        }

        for(int i = 0; i < lslist.size(); i++) {
            // Constants
            Vector3D nx = its.normal;
            double pA = 1/(lslist.at(i)->getArea());
            Vector3D ny = lslist.at(i)->getNormal();
            
            for(int j = 0; j < spp; j++){
                // Constants
                Vector3D y = lslist.at(i)->sampleLightPosition();
                Vector3D wi = (y - its.itsPoint).normalized();
                Ray *sha = new Ray(its.itsPoint, wi, r.depth + 1, 0.0001, (y-its.itsPoint).length());
                Intersection sha_i;

                if(Utils::getClosestIntersection(*sha, objList, sha_i) == 0) {

                    float G = (std::fmax(0.0, dot(nx, wi))*std::fmax(0.0, dot(-wi, ny)))/(y-its.itsPoint).lengthSq();
                    Vector3D L_dir = L_dir + (lslist.at(i)->getIntensity()*its.shape->getMaterial().getReflectance(nx, r.d, wi)*G)/pA;

                }

                


            }
        }

        L_dir = L_dir/spp;

        return L_dir;
    }



    return L_dir;
}