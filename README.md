# Rover path from lidar measurements

Consider we have a wheeled robot as in figure 1, which is equiped with a 2D LIDAR allowing it to measure distance from the robot to the objects in the environment.

![Wheeled Robot](./img/robot.png)

We want to estimate the position of the robot in the field by aligning the LIDAR scans, which consist on a set of two dimensinal points.

![LIDAR scans](./img/lidarScans.png)

Let $S_{prev}$ be the first LIDAR scan and $S_{new}$ be a second one. We want to find the rotation $\theta$ and translation $T$ so that, once a transformation is applied, $S_{prev}$ and $S_{new}$ are aligned.

![Consecutive scans](./img/consecutiveScans.png)

In this repository, we explore algorithms to solve the problem stated and use the found transformations to determine the robot's path in the environment.
