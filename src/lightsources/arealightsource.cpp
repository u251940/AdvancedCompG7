#include "arealightsource.h"

AreaLightSource::AreaLightSource(Square* areaLightsource_) :
    myAreaLightsource(areaLightsource_), distribution(1/(areaLightsource_->v1.length()*areaLightsource_->v2.length()))
{ }



Vector3D AreaLightSource::getIntensity() const
{
    return myAreaLightsource->getMaterial().getEmissiveRadiance();
}


Vector3D AreaLightSource::sampleLightPosition()   const
{
    //New Random Pos inside Area Lightsource
    double a = rand() / (double)RAND_MAX;
    double b = rand() / (double)RAND_MAX;
    Vector3D pos = myAreaLightsource->corner + myAreaLightsource->v1*a + myAreaLightsource->v2*b;
    return pos;
}

