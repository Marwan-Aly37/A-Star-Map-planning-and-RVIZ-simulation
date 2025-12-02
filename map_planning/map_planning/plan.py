#!/usr/bin/python3
'''
Author: Marwan Aly

A* Map planning and RVIZ simulation

'''


import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped,Point,TransformStamped
from nav_msgs.msg import OccupancyGrid,Path,MapMetaData
from std_msgs.msg import Header,ColorRGBA
from visualization_msgs.msg import Marker,MarkerArray
import numpy as np
import heapq
import tf2_ros

class Map(Node):
    def __init__(self):
        super().__init__("map")
        self.gridWidth = 10     #Change width of map
        self.gridHeight = 10    #Change height of map
        self.resolution = 0.5
        self.size = self.gridWidth*self.gridHeight
        self.grid = self.createGrid()
        self.obstacleThreshold = 50
        self.start = (0,0)  #Change start point
        self.goal = (5,5)   #Change goal point
        self.neighbours = [(0,1),(1,0),(0,-1),(-1,0)]
        self.path = []
        self.g_cost = {self.start: 0}
        self.q = []
        heapq.heappush(self.q,(0,self.start))
        self.follow = {}
        self.walls = []

        self.pubGrid = self.create_publisher(OccupancyGrid,"grid",10) 
        self.pubPath = self.create_publisher(Path, "path", 10)
        self.pubMarker_start = self.create_publisher(Marker, "markerStart", 10)
        self.pubMarker_goal = self.create_publisher(Marker, "markerGoal", 10)
        self.pubMarker_wall = self.create_publisher(MarkerArray, "markerWall",10)
        self.pubMarker_path = self.create_publisher(Marker, "markerPath", 10)
        self.broadcaster = tf2_ros.TransformBroadcaster(self)
        self.timer = self.create_timer(0.5,self.timer_callback)
        self.publishGrid()
        self.astar()

    def createGrid(self):
        grid = np.random.randint(0,80,self.size)   #Change Obstacle appearence ratio 
        grid = grid.reshape(self.gridWidth,self.gridHeight)
        return grid

    def timer_callback(self):
        x,y = self.start
        self.publishMarker(x, y, (0.0, 0.0, 1.0, 1.0),"start")
        
        x,y = self.goal
        self.publishMarker(x, y, (0.0, 1.0, 0.0, 1.0),"goal")
        
        self.publishMarkerArray_wall()
        self.publishMarker_path()
        
        self.broadcast()

    def broadcast(self):
        transform = TransformStamped()
        transform.header.stamp = self.get_clock().now().to_msg()
        transform.header.frame_id = 'map'
        transform.child_frame_id = 'planner_frame'

        transform.transform.translation.x = 1.0
        transform.transform.translation.y = 1.0
        transform.transform.translation.z = 0.0

        transform.transform.rotation.x = 0.0
        transform.transform.rotation.y = 0.0
        transform.transform.rotation.z = 0.0
        transform.transform.rotation.w = 1.0
        
        self.broadcaster.sendTransform(transform)

    def publishMarker(self, x, y, color,label):
        marker = Marker()
        marker.header.frame_id = "map"
        marker.header.stamp = self.get_clock().now().to_msg()
        marker.ns = "points"
        marker.type = Marker.SPHERE
        marker.action = Marker.ADD
        marker.pose.position.x = float(x) * self.resolution
        marker.pose.position.y = float(y) * self.resolution
        marker.pose.position.z = 0.0
        marker.pose.orientation.w = 1.0
        marker.scale.x = 0.2
        marker.scale.y = 0.2
        marker.scale.z = 0.2

        r,g,b,a = color
        colors = ColorRGBA()
        colors.r = r
        colors.g = g
        colors.b = b
        colors.a = a

        marker.color = colors

        if(label == "start"):
            marker.id = 0
            self.pubMarker_start.publish(marker)

        elif(label == "goal"):
            marker.id = 1
            self.pubMarker_goal.publish(marker)
        
    def publishMarkerArray_wall(self):
        markerArray_wall = MarkerArray()
        marker_id = 0
        for x,y in self.walls:
            marker_wall = Marker()
            marker_wall.header.frame_id = "map"
            marker_wall.header.stamp = self.get_clock().now().to_msg()
            marker_wall.ns = "walls"
            marker_wall.id = marker_id
            marker_id += 1

            marker_wall.type = Marker.CUBE
            marker_wall.action = Marker.ADD
            marker_wall.pose.position.x = float(x) * self.resolution
            marker_wall.pose.position.y = float(y) * self.resolution
            marker_wall.pose.position.z = 0.0
            marker_wall.pose.orientation.w = 1.0

            marker_wall.scale.x = 0.2
            marker_wall.scale.y = 0.2
            marker_wall.scale.z = 0.2

            marker_wall.color.r = 1.0
            marker_wall.color.g = 0.0
            marker_wall.color.b = 0.0
            marker_wall.color.a = 1.0


            markerArray_wall.markers.append(marker_wall)

        self.pubMarker_wall.publish(markerArray_wall)

    def publishMarker_path(self):
        marker_path = Marker()
        marker_path_id = 0
        marker_path.header.frame_id = "map"
        marker_path.header.stamp = self.get_clock().now().to_msg()
        marker_path.ns = "path"
        marker_path.id = marker_path_id
        marker_path_id += 1

        marker_path.type = Marker.LINE_STRIP
        marker_path.action = Marker.ADD
        marker_path.pose.position.x = 0.0
        marker_path.pose.position.y = 0.0
        marker_path.pose.position.z = 0.0
        marker_path.pose.orientation.w = 1.0

        marker_path.scale.x = 0.2
        marker_path.scale.y = 0.0
        marker_path.scale.z = 0.0

        marker_path.color.r = 0.0
        marker_path.color.g = 1.0
        marker_path.color.b = 1.0
        marker_path.color.a = 1.0
        
        for x,y in self.path:
            p = Point()
            p.x = float(x) * self.resolution
            p.y = float(y) * self.resolution
            p.z = 0.0
            marker_path.points.append(p)

        self.pubMarker_path.publish(marker_path)

    def publishGrid(self):
        x,y = self.start
        msg = OccupancyGrid()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = "map"

        msg.info = MapMetaData()
        msg.info.width = self.gridWidth
        msg.info.height = self.gridHeight
        msg.info.resolution = self.resolution
        msg.info.origin.position.x = float(x) * self.resolution
        msg.info.origin.position.y = float(y) * self.resolution

        msg.data = self.grid.flatten().astype(int).tolist()
        self.pubGrid.publish(msg)

    def publishPath(self,path):
        msg = Path()
        msg.header.frame_id = "map"
        msg.header.stamp = self.get_clock().now().to_msg()

        for x,y in path:
            pose = PoseStamped()
            pose.header.frame_id = "map"
            pose.pose.position.x = float(x) * self.resolution
            pose.pose.position.y = float(y) * self.resolution
            pose.pose.position.z = 0.0
            msg.poses.append(pose)

        self.pubPath.publish(msg)

    def distance(self,x1,x2,y1,y2):
        dist = np.sqrt(((x2 - x1)**2) + ((y2 - y1)**2))
        return dist
    
    def astar(self):
        while(self.q):

            fcost, self.current = heapq.heappop(self.q)
            
            if(self.current == self.goal):
                while (self.current in self.follow):
                    self.path.append(self.current)
                    self.current = self.follow[self.current]
                self.path.append(self.start)
                self.path.reverse()
                self.get_logger().info("Path Found")
                self.publishPath(self.path)
                return
            
            for dx,dy in self.neighbours:
                self.nx = self.current[0] + dx
                self.ny = self.current[1] + dy
                
                if(self.nx < 0 or self.nx >= self.gridWidth or self.ny < 0 or self.ny >= self.gridHeight):
                    continue

                if(self.grid[self.nx][self.ny] > self.obstacleThreshold):
                    self.walls.append((self.nx,self.ny))
                    continue
                
                n_cost = self.g_cost[self.current] + 1

                if(((self.nx,self.ny) not in self.g_cost) or (n_cost < self.g_cost[(self.nx,self.ny)])):
                    self.g_cost[(self.nx,self.ny)] = n_cost
                    f_cost = n_cost + self.distance(self.nx, self.goal[0], self.ny, self.goal[1])
                    heapq.heappush(self.q, (f_cost,(self.nx,self.ny)))
                    self.follow[(self.nx,self.ny)] = self.current

        if(not self.path):
            self.get_logger().info("No path found")
        
        return



def main():
    rclpy.init()
    map = Map()
    rclpy.spin(map)
    map.destroy_node()
    rclpy.shutdown()

if __name__ == "__main__":
    main()