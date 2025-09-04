/*
--Node description: 
When node is created it will receive all messages with the topic "the_answer"
and will print them on the terminal using Logger.
*/

/*
--Software changes:
(1) created 31.3.2025: developer-Tilmann Koster reviewer(s)-Niek Ottens 
(2) changed 01.4.2025: changed subscriber to Int32MultiArray to match publisher : developer-Tilmann Koster reviewer(s)-Niek Ottens 
*/

//-- tester: Sander Gieling

//--general includes 
#include "rclcpp/rclcpp.hpp"

//--custom includes 
#include "std_msgs/msg/int32_multi_array.hpp"

//--using 
using namespace std::placeholders;

//--Node class 
class TemplateSubscriber : public rclcpp::Node
{
public:
  //-- constructor
  TemplateSubscriber() : Node("templatesubscriber_node")
  {
    //--subscription
    subscriber_theanswer_ = this->create_subscription<std_msgs::msg::Int32MultiArray>(
      "the_answer", 10,
      std::bind(&TemplateSubscriber::subscriber_theanswer_callback, this, _1));
  }

private:
  //-- callback
  void subscriber_theanswer_callback(const std_msgs::msg::Int32MultiArray::SharedPtr msg)
  { 
    // print ontvangen vector
    std::string output = "[";
    for (size_t i = 0; i < msg->data.size(); ++i) {
      output += std::to_string(msg->data[i]);
      if (i < msg->data.size() - 1) {
        output += ", ";
      }
    }
    output += "]";
    RCLCPP_INFO(this->get_logger(), "Received vector: %s", output.c_str());
  }
  
  //--rclcpp variables:
  rclcpp::Subscription<std_msgs::msg::Int32MultiArray>::SharedPtr subscriber_theanswer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<TemplateSubscriber>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
