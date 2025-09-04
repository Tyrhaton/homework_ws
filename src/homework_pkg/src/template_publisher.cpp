/*
--Node description:
...what the node is doing (functionally)...
When node is created the node prints the answer to all every 1000 milliseconds

*/

/*
--Software changes:
one line per change
(1) created 31.3.2025: developer-Tilmann Koster reviewer(s)-Niek Ottens
(2) changed 01.4.2025: xxx functionality added ... : developer-Tilmann Koster reviewer(s)-Niek Ottens
...
*/

//-- tester: Sander Gieling

//--general includes
#include <cstdlib>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32_multi_array.hpp"

//--custom includes
#include "std_msgs/msg/int32.hpp" //header for the standard message that is used for communication

class TemplatePublisher : public rclcpp::Node
{
public:
	//-- constuctor:
	TemplatePublisher() : Node("templatepublisher_node")
	{
		//--communication and timer objects:
		publisher_theanswer_ = this->create_publisher<std_msgs::msg::Int32MultiArray>("the_answer", 10);
		timer_theanswer_ = this->create_wall_timer(
			std::chrono::milliseconds(1000),
			std::bind(&TemplatePublisher::timer_theanswer_function, this));

		//--customs functions:
	}

	//-- communication and timer functions
	void timer_theanswer_function()
	{
		std_msgs::msg::Int32MultiArray message;
		message.data = {1, 2, 3};
		publisher_theanswer_->publish(message);

		RCLCPP_INFO(this->get_logger(), "Published vector: [%d, %d, %d]",
					message.data[0], message.data[1], message.data[2]);
	}

private:
	//--rclcpp variables:

	rclcpp::Publisher<std_msgs::msg::Int32MultiArray>::SharedPtr publisher_theanswer_;
	rclcpp::TimerBase::SharedPtr timer_theanswer_;

	//--custom variables:
};

int main(int argc, char *argv[])
{
	rclcpp::init(argc, argv);
	auto node = std::make_shared<TemplatePublisher>();
	rclcpp::spin(node);
	rclcpp::shutdown();
	return 0;
}