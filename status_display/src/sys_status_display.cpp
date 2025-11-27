#include <QApplication>
#include <QLabel>
#include <QString>
#include <sstream>
#include "rclcpp/rclcpp.hpp"
#include "status_interfaces/msg/system_status.hpp"

using SystemStatus = status_interfaces::msg::SystemStatus;

class SysStatusDisplay : public rclcpp::Node {
public:
    SysStatusDisplay() : Node("sys_status_display") {
        // 创建话题订阅者
        subscription_ = this->create_subscription<SystemStatus>(
            "sys_status", 10, [this](const SystemStatus::SharedPtr msg) -> void {
                label_->setText(get_qstr_from_msg(msg));
            });

        // 初始化QLabel（用空消息对象初始化显示）
        label_ = new QLabel(get_qstr_from_msg(std::make_shared<SystemStatus>()));
        label_->show();
    }

    // 消息转QString的工具方法
    QString get_qstr_from_msg(const SystemStatus::SharedPtr msg) {
        std::stringstream show_str;
        show_str << "========系统状态可视化显示工具========" << "\n"
                 << "** 时间 :\t" << msg->stamp.sec << "\n"
                 << "** 用 户 名 :\t" << msg->host_name << "\n"
                 << "** CPU使用率 :\t" << msg->cpu_percent << "%" << "\n"
                 << "** 内存使用率 :\t" << msg->memory_percent << "%" << "\n"
                 << "** 内存总大小 :\t" << msg->memory_total << "MB" << "\n"
                 << "** 剩余有效内存 :\t" << msg->memory_available << "MB" << "\n"
                 << "** 网络发送量 :\t" << msg->net_sent << "MB" << "\n"
                 << "** 网络接收量 :\t" << msg->net_recv << "MB" << "\n"
                 << "=======================================";
        return QString::fromStdString(show_str.str());
    }

private:
    // 订阅者对象
    rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;
    // Qt标签控件（用于显示数据）
    QLabel* label_;
};

int main(int argc, char **argv) {
    // 初始化ROS 2
    rclcpp::init(argc, argv);
    // 初始化Qt应用
    QApplication app(argc, argv);

    // 创建自定义节点
    auto node = std::make_shared<SysStatusDisplay>();
    // 单独开线程处理ROS 2的spin（避免阻塞Qt事件循环）
    std::thread spin_thread([node]() -> void { rclcpp::spin(node); });
    spin_thread.detach();

    // 启动Qt事件循环
    app.exec();
    // 关闭ROS 2
    rclcpp::shutdown();
    return 0;
}