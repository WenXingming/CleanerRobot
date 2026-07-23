#pragma once

#include <optional>
#include <stdexcept>

#include "pose.h"

struct RobotConfig {
    explicit RobotConfig(Pose initial_pose = Pose{}, std::optional<Coordinate> danger_point = std::nullopt, std::optional<Coordinate> clean_point = std::nullopt)
        : initial_pose_(initial_pose) {
        if (danger_point) {
            set_danger_point(*danger_point);
        }
        if (clean_point) {
            set_clean_point(*clean_point);
        }
    }

    const Pose& initial_pose() const noexcept {
        return initial_pose_;
    }

    void set_danger_point(Coordinate point) {
        if (point == initial_pose_.position) {
            throw std::invalid_argument{
                "danger point must differ from initial position" };
        }
        danger_point_ = point;
    }

    const std::optional<Coordinate>& danger_point() const noexcept {
        return danger_point_;
    }

    void set_clean_point(Coordinate point) {
        if (point == initial_pose_.position) {
            throw std::invalid_argument{
                "clean point must differ from initial position" };
        }
        clean_point_ = point;
    }

    const std::optional<Coordinate>& clean_point() const noexcept {
        return clean_point_;
    }

private:
    const Pose initial_pose_;
    std::optional<Coordinate> danger_point_; // 历史需求，单个点（可配置），暂未升级到 vector
    std::optional<Coordinate> clean_point_;
};
