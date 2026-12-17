#include <gtest/gtest.h>

#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <ros2_helpers/parameters.hpp>

class FloatParamRange : public ::testing::Test {
 protected:
  static void SetUpTestSuite() { rclcpp::init(0, nullptr); }
  static void TearDownTestSuite() { rclcpp::shutdown(); }

  void bind(double override_value) {
    node_ = std::make_shared<rclcpp::Node>("float_param_range", rclcpp::NodeOptions().append_parameter_override("radius", override_value));
    helper_.initialize(node_);
    helper_.bindFloatParam("radius", radius_, 0.0, 10.0, "Footprint radius");
    helper_.setupParameterCallback();
    helper_.loadBoundParameters();
  }

  rclcpp::Node::SharedPtr node_;
  parameters::ParameterHelper helper_;
  double radius_ = 0.3;
};

TEST_F(FloatParamRange, AcceptsRadiusOffTheMillimeterGrid) {
  ASSERT_NO_THROW(bind(0.33376412));
  EXPECT_DOUBLE_EQ(radius_, 0.33376412);
  EXPECT_TRUE(node_->set_parameter(rclcpp::Parameter("radius", 0.46512345)).successful);
  EXPECT_DOUBLE_EQ(radius_, 0.46512345);
}

TEST_F(FloatParamRange, RefusesOverrideOutOfRange) {
  EXPECT_THROW(bind(10.0001), rclcpp::exceptions::InvalidParameterValueException);
  EXPECT_THROW(bind(-0.0001), rclcpp::exceptions::InvalidParameterValueException);
}

TEST_F(FloatParamRange, RefusesUpdateOutOfRange) {
  bind(0.3);
  EXPECT_FALSE(node_->set_parameter(rclcpp::Parameter("radius", 10.0001)).successful);
  EXPECT_FALSE(node_->set_parameter(rclcpp::Parameter("radius", -0.0001)).successful);
  EXPECT_DOUBLE_EQ(radius_, 0.3);
}
