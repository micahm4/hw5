/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <vector>

Search::Search(Mothership &mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount())
{
}

SearchResult Search::findShipwreck()
{
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
  const std::vector<Location> &abysses = mothership.getAbysses();
  int robotCount = mothership.getRobotCount();

  std::vector<int> safeEnds(robotCount, TETHER_LENGTH);
  std::vector<bool> finished(robotCount, false);
  int remaining = robotCount;

  for (const Location &abyss : abysses) {
    if (abyss.robot >= 0 && abyss.robot < mothership.getRobotCount()) {
      safeEnds[abyss.robot] = std::min(safeEnds[abyss.robot], abyss.segment - 1);
    }
  }


  while (remaining > 0) {
    for (int robot = 0; robot < robotCount; ++robot) {
      if (finished[robot]) {
        continue;
      }

      int position = mothership.getRobotPosition(robot);

      if (position >= safeEnds[robot]) {
        finished[robot] = true;
        --remaining;
        continue;
      }

      mothership.switchToRobot(robot);

      int turnEnd = std::min(safeEnds[robot], position + 1000);

      while (mothership.getRobotPosition(robot) < turnEnd) {
      int currentPosition = mothership.getRobotPosition(robot);
      

      int dist = std::min(MAX_SEGMENTS_PER_DRIVE, turnEnd - currentPosition);

      DriveResult result = mothership.driveActiveRobot(dist);

      if (result.reason == DriveStopReason::ShipwreckFound) {
        SearchResult found;
        found.isFound = true;
        found.location = Location{robot, mothership.getRobotPosition(robot)};
        return found;
      }

      if (result.reason == DriveStopReason::DebrisFound) {
        seafloorSurvey.recordDebris(Location{robot, mothership.getRobotPosition(robot)});
      }
    }

      if (mothership.getRobotPosition(robot) >= safeEnds[robot]) {
        finished[robot] = true;
        --remaining;
      }
    }
  }

    SearchResult notFound;
    notFound.isFound = false;
    return notFound;
}
