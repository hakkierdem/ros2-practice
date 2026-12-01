# ROS 2 ile Mobil Robot Simülasyonu ve Navigasyon

Bu depo, ROS 2’yi uygulamalı öğrenirken geliştirdiğim iki C++ paketi içeriyor. İlkinde hareketli bir gözlemcinin koordinat sisteminde verilen hedefi TF2 ile harita koordinatlarına dönüştürüyorum. İkincisinde diferansiyel sürüşlü `vehicle_blue` robotunu Gazebo’da simüle edip kayıtlı bir harita üzerinde Nav2 ile hedefe yönlendiriyorum.

## Paketler

| Paket | İçerik |
| --- | --- |
| [`target_pipeline`](src/target_pipeline) | Hareketli `observer` koordinat sisteminin dönüşümünü yayımlar. `/pose_topic` üzerinden gelen `PoseStamped` mesajlarını zaman damgasına göre kontrol eder ve `map` koordinatlarına dönüştürülen hedefi `/transformed_target` üzerinden yayımlar. |
| [`ground_robot_control`](src/ground_robot_control) | `vehicle_blue` robotunun Gazebo simülasyonunu içerir. Gazebo ile ROS 2 arasında LiDAR, odometri, simülasyon saati, TF ve hız komutlarını aktarır. Kayıtlı harita üzerinde konum kestirimi için AMCL, navigasyon için Nav2 kullanır. |

## Kurulum

Ubuntu 24.04 ve ROS 2 Jazzy Desktop kurulu bir ortamda aşağıdaki komutları çalıştır. `ros-jazzy-ros-gz`, Jazzy ile uyumlu Gazebo Harmonic sürümünü ve ROS–Gazebo köprüsünü kurar. [Gazebo kurulum belgesi](https://gazebosim.org/docs/harmonic/ros_installation/) · [Nav2 kurulum belgesi](https://docs.nav2.org/jazzy/getting_started/build_and_install/local_installation/)

```bash
sudo apt update
sudo apt install ros-dev-tools ros-jazzy-ros-gz ros-jazzy-navigation2 ros-jazzy-nav2-bringup

git clone https://github.com/hakkierdem/ros2-practice.git
cd ros2-practice
source /opt/ros/jazzy/setup.bash
colcon build
source install/setup.bash
```

`colcon build` çalışma alanındaki paketleri derler. Son `source` komutu, derlenen paketleri mevcut terminalde ROS 2’ye tanıtır.

## Gazebo’da navigasyon

```bash
ros2 launch ground_robot_control vehicle_blue_bringup.launch.py
```

Bu komut Gazebo’yu, ROS–Gazebo köprüsünü, kayıtlı haritayı, AMCL’yi, Nav2’yi ve RViz’i birlikte başlatır. RViz’de **2D Goal Pose** aracını kullanarak hedef konumu ve yönü seç. Robotun haritadaki başlangıç konumunu düzeltmen gerekirse **2D Pose Estimate** aracını kullan. [RViz hedef aracı](https://github.com/ros2/rviz/blob/jazzy/rviz_default_plugins/src/rviz_default_plugins/tools/goal_pose/goal_tool.cpp) · [Nav2 hızlı başlangıç kılavuzu](https://docs.nav2.org/jazzy/getting_started/quickstart/quickstart/)

## TF2 ile hedef dönüşümü

```bash
ros2 launch target_pipeline target_pipeline.launch.py
```

Bu örneği Gazebo açmadan çalıştırabilirsin. Çalışma alanını tanıttığın ikinci bir terminalde aşağıdaki komutla dönüştürülen hedefleri izle:

```bash
ros2 topic echo /transformed_target
```

Hedefin `observer` sistemindeki koordinatları sabittir. `observer` hareket ettikçe aynı hedefin `map` sistemindeki koordinatları değişir.
