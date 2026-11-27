/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int count) :
  debrisLocations(count), robotCount(count) {
    
  }

void SeafloorSurvey::recordDebris(Location location)
{
  /* TOY APPROACH*/
  debrisLocations[location.robot].push_back(location.segment);

  debrisLocations[location.robot].begin(), debrisLocations[location.robot].end();

}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int sig =0;

  int firstR = location.robot;
  int leftR = (location.robot - 1 + robotCount) % robotCount;
  int rightR = (location.robot + 1) % robotCount;

  int minSeg = std::max(0, location.segment - SIGNAL_RANGE);
  int maxSeg = location.segment + SIGNAL_RANGE;

  for (int robot : {firstR, leftR, rightR}) {
    const std::vector<int>& segments = debrisLocations[robot];

    auto start = std::lower_bound(segments.begin(), segments.end(), minSeg);
    auto finish = std::upper_bound(segments.begin(), segments.end(), maxSeg);

    sig += finish - start;
  }
  return sig;
  
}

/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/