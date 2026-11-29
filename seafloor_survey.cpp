/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int robotCount):robotCount(robotCount){}


void SeafloorSurvey::recordDebris(Location location)
{
  std::vector<int>& positions = debrisByRobot[location.robot];

  if (positions.empty() || positions.back() != location.segment) {
    positions.push_back(location.segment);
  }
  /* TOY APPROACH*/
  //debrisLocations.push_back(location);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  /* TOY APPROACH */
  if (robotCount <= 0)
  {
    return 0;
  }


const int paths[3] = {
  location.robot, (location.robot + robotCount - 1) % robotCount, (location.robot + 1) % robotCount

};

const int low = location.segment - SIGNAL_RANGE;
const int high = location.segment + SIGNAL_RANGE;

int strength = 0;

for (int i = 0; i < 3; ++i){
  bool alreadyCounted = false;

  for (int j = 0; j < i; ++j){
    if (paths[i] == paths[j]) {
      alreadyCounted = true;
      break;
    }
  }
  if (alreadyCounted){
    continue;
  }
  auto found = debrisByRobot.find(paths[i]);

  if (found == debrisByRobot.end()){
    continue;
  }
  const std::vector<int>& positions = found->second; 

  auto first = std::lower_bound(positions.begin(),positions.end(), low);

  auto last = std::upper_bound(positions.begin(),positions.end(), high);

  strength += static_cast<int>(last-first);
}

  return strength;

}




/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/