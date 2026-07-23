# CleanerRobot 概要 UML

这张图只展示系统对外可见的核心组件，隐藏 `Executor` 内部的活动状态、点类型和容量管理细节。

```mermaid
classDiagram
    direction LR

    class Executor {
        <<orchestrator>>
        +Executor(Alert, Clean, Wifi)
        +initialize(RobotConfig, WifiConfig)
        +current_pose() Pose
        +execute(Command, int)
        +configure_danger_point(Coordinate) bool
        +cancel_danger_point(Coordinate) bool
        +configure_clean_point(Coordinate) bool
        +cancel_clean_point(Coordinate) bool
    }

    class RobotConfig {
        <<configuration>>
        +RobotConfig(Pose)
        +initial_pose() Pose
        +set_danger_point(Coordinate)
        +set_clean_point(Coordinate)
    }

    class WifiConfig {
        <<configuration>>
        +set_message_format(WifiMessageFormat)
        +message_format() WifiMessageFormat
    }

    class Pose {
        <<value object>>
        +Coordinate position
        +Heading heading
    }

    class Coordinate {
        <<value object>>
        +int x
        +int y
        +equals(Coordinate) bool
    }

    class Heading {
        <<enumeration>>
        North
        East
        South
        West
    }

    class Command {
        <<enumeration>>
        TurnLeft
        TurnRight
        TurnAround
        Forward
        Backward
    }

    class WifiMessageFormat {
        <<enumeration>>
        Json
        Binary
    }

    class Alert {
        <<interface>>
        +alert(int, int, int)
    }

    class Clean {
        <<interface>>
        +clean(int, int)
    }

    class Wifi {
        <<interface>>
        +send_json(string)
        +send_msg(WifiMsg)
    }

    class WifiMsg {
        <<transport value>>
        +int x
        +int y
        +int action
    }

    Executor ..> RobotConfig : initializes from
    Executor ..> WifiConfig : selects format
    Executor --> Pose : owns current state
    Executor ..> Command : executes
    Executor ..> Alert : injected interface
    Executor ..> Clean : injected interface
    Executor ..> Wifi : injected interface

    RobotConfig *-- Pose : initial pose
    Pose *-- Coordinate
    Pose --> Heading
    WifiConfig --> WifiMessageFormat
    Wifi ..> WifiMsg : binary payload
```

## 架构要点

- `Executor` 是唯一的业务编排核心，负责移动、触发告警或清扫，并向 Wifi 上报状态。
- `Alert`、`Clean`、`Wifi` 是外部能力接口，由组合根注入具体实现。
- `RobotConfig` 提供机器人初始姿态和点位配置；`WifiConfig` 只负责选择消息格式。
- `Pose`、`Coordinate`、`Heading` 和各类枚举是支撑业务的值类型，不承担业务编排。
- `WifiMsg` 仅表示二进制传输数据，不参与机器人业务状态管理。

以下实现细节未在概要图中展开：`Executor::Activity`、`Executor::PointKind`、`Executor::ConfiguredPoint` 以及最多 16 个配置点的内部容器。
