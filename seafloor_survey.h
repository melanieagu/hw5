/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>
//added
#include <unordered_map>

#include "mothership.h"

class SeafloorSurvey
{
public:
  SeafloorSurvey(int robotCount);
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE

private:
  //std::vector<Location> debrisLocations; // TOY APPROACH
  int robotCount;
  std::unordered_map<int,std::vector<int>> debrisByRobot;

  // int discoveriesRecorded = 0; // EXAMPLE
};
