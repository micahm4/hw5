/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <queue>
#include <vector>

Search::Search(Mothership &mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount())
{
}

SearchResult Search::findShipwreck()
{
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
  const std::vector<Location> &abysses = mothership.getAbysses();

  std::vector<int>abyssSegments(mothership.getRobotCount(), TETHER_LENGTH);

  for (const Location &abyss : abysses) {
    if (abyss.robot >= 0 && abyss.robot < mothership.getRobotCount()) {
      abyssSegments[abyss.robot] = std::min(abyssSegments[abyss.robot], abyss.segment);
    }
  }




  for (int robot = 0; robot < mothership.getRobotCount(); ++robot)
  {
    int signal = seafloorSurvey.getSignalStrength({robot, mothership.getRobotPosition(robot)});

    robotQueue.push(RobotPriority{robot, signal});
  }

  while (!robotQueue.empty()) {
    RobotPriority curr = robotQueue.top();
    robotQueue.pop();

    int robot = curr.robot;

    int lastSegment = abyssSegments[robot];

    if(lastSegment > 0 && lastSegment < TETHER_LENGTH) {
      lastSegment--;
    }

    if (mothership.getRobotPosition(robot) >= lastSegment) {
      continue;
    }

    mothership.switchToRobot(robot);

    while (mothership.getRobotPosition(robot) < lastSegment) {

        const int safeDistance = lastSegment - mothership.getRobotPosition(robot);

      DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));

      if (result.reason == DriveStopReason::ShipwreckFound) {
        SearchResult found;
        found.isFound = true;
        found.location = Location{robot, mothership.getRobotPosition(robot)};
        return found;
      }
    

    if (result.reason == DriveStopReason::DebrisFound) {
      seafloorSurvey.recordDebris({robot, mothership.getRobotPosition(robot)});
      break;
    }
  }

    //add back if more to search
    if (mothership.getRobotPosition(robot) < lastSegment) {
      int signal = seafloorSurvey.getSignalStrength({robot, mothership.getRobotPosition(robot)});

      robotQueue.push(RobotPriority{robot, signal});
    }
  }

    SearchResult notFound;
    notFound.isFound = false;
    return notFound;
}
