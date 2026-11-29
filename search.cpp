/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"
#include <set>
#include <utility>
#include <vector>

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount())
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
}

SearchResult Search::findShipwreck()
{
  const int count = mothership.getRobotCount();

  if (count <= 0){
    return SearchResult{false, Location{}};
  }
  std::vector<int> limits(count, TETHER_LENGTH);

  for (const Location &abyss : mothership.getAbysses()){
    limits[abyss.robot] = std:: min (limits[abyss.robot], abyss.segment-1);
  }

  using Entry = std::pair<long long, int>;

  std::set<Entry> candidates; 
  std::vector<long long> scores(count,0);

  const long long signalWeight = 20000;

  auto calculateScore = [&](int robot) -> long long 
  {
    const int position = mothership.getRobotPosition(robot);
    const int signal = seafloorSurvey.getSignalStrength(Location{robot,position});
    return static_cast<long long>(position) - signalWeight * signal;
  };

  for (int robot = 0; robot < count; ++robot)
  {
    if (mothership.getRobotPosition(robot) < limits[robot]){
      scores[robot] = calculateScore(robot);
      candidates.insert(Entry{scores[robot],robot});
    }
  }

  while (!candidates.empty())
  {
    auto best = candidates.begin();
    const int robot = best->second;
    candidates.erase(best);
    const int start = mothership.getRobotPosition(robot);
    const int signal = seafloorSurvey.getSignalStrength(Location{robot,start});
    const int batchDistance = signal > 0 ? SIGNAL_RANGE : 4 * SIGNAL_RANGE;

    const int target = std::min(limits[robot], start + batchDistance);

    if (mothership.getActiveRobot() != robot){
      mothership.switchToRobot(robot);
    }
    bool discoveredDebris = false; 

    while(mothership.getRobotPosition(robot) < target){
      const int remaining = target - mothership.getRobotPosition(robot);

      DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, remaining));

      const int position = mothership.getRobotPosition(robot);

      if (result.reason == DriveStopReason::ShipwreckFound){
        return SearchResult{true, Location{robot, position}};
      }
      if (result.reason == DriveStopReason::DebrisFound){
        seafloorSurvey.recordDebris(Location{robot, position});
        discoveredDebris = true;
        break;
      }
    }
    const int affected[3] = {robot, (robot + count -1) % count, (robot + 1)%count};

    const int affectedCount = discoveredDebris ? 3 : 1;

    for (int i = 0; i < affectedCount; ++i) {
      const int current = affected[i];
      bool alreadyUpdated = false;
      for (int j=0; j < i; ++j){
        if (affected[j] == current){
          alreadyUpdated = true; 
          break;
        }
      }
      if (alreadyUpdated){
        continue;
      }
      candidates.erase(Entry{scores[current], current});
      if (mothership.getRobotPosition(current) < limits[current]){
        scores[current] = calculateScore(current);
        candidates.insert(Entry{scores[current],current});
      }
    }
  }
  return SearchResult{false,Location{}};
}
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
  /*const std::vector<Location> &abysses = mothership.getAbysses();
  for (int robot = 0; robot < mothership.getRobotCount(); ++robot)
  {
    bool hasAbyss = false;
    int abyssSegment = 0;
    for (const Location &abyss : abysses)
    {
      if (abyss.robot == robot)
      {
        hasAbyss = true;
        abyssSegment = abyss.segment;
        break;
      }
    }
    

    int lastSegment = TETHER_LENGTH;
    if (hasAbyss)
    {
      lastSegment = std::min(TETHER_LENGTH, abyssSegment - 1);
    }

    if (mothership.getRobotPosition(robot) >= lastSegment)
    {
      continue;
    }
    mothership.switchToRobot(robot);

    while (mothership.getRobotPosition(robot) < lastSegment)
    {
      const int safeDistance = lastSegment - mothership.getRobotPosition(robot);
      DriveResult result = mothership.driveActiveRobot(
          std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));

      if (result.reason == DriveStopReason::ShipwreckFound)
      {
        return SearchResult{true, Location{robot, mothership.getRobotPosition(robot)}};
      }

      if (result.reason == DriveStopReason::DebrisFound)
      {
        seafloorSurvey.recordDebris({robot, mothership.getRobotPosition(robot)});
      }
    }
  }

  return SearchResult{false, Location{}};
}
*/