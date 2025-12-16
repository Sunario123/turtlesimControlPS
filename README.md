# Program Simulasi TURTLESIM Dengan Controller PS

## Cara Compile & Run

### Persiapan dan instalasi 
```bash
sudo apt install joystick
sudo apt install ros-humble-joy
```

### Terminal 1
run node untuk penghubung joystick
```bash
ros2 run joy joy_node
```

### Terminal 2
run ROS nya
```bash
ros2 run pkg1 node
```

### Terminal 3
run Turtlesim dan nanti akan keluar turtlenya
```bash
ros2 run turtlesim turtlesim_node
```