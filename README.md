送货小车启动命令：
终端1：ros2 launch delivery_robot bringup.launch.py（一键启动小车+rviz）
终端2：ros2 service call /delivery_order delivery_interfaces/srv/DeliveryOrder \
      "{order_id: 'C1', x: 2.0, y: 2.0, item_name: '货物'}"
      (发布送货地址服务要求）
