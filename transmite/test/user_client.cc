#include "etcd.hpp"
#include "channel.hpp"
#include "utils.hpp"
#include <gflags/gflags.h>
#include <gtest/gtest.h>
#include <thread>
#include "user.pb.h"
#include "base.pb.h"

DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

DEFINE_string(etcd_host, "http://127.0.0.1:2379", "服务注册中心地址");
DEFINE_string(base_service, "/service", "服务监控根目录");
DEFINE_string(user_service, "/service/user_service", "服务监控根目录");

yjz::ServiceManager::ptr user_channels;
void reg_user(const std::string &nickname, const std::string &pswd) {
    auto channel = user_channels->choose(FLAGS_user_service);//获取通信信道
    ASSERT_TRUE(channel);

    yjz::UserRegisterReq req;
    req.set_request_id(yjz::uuid());
    req.set_nickname(nickname);
    req.set_password(pswd);

    yjz::UserRegisterRsp rsp;
    brpc::Controller cntl;
    yjz::UserService_Stub stub(channel.get());
    stub.UserRegister(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}

void set_user_avatar(const std::string &uid, const std::string &avatar) {
    auto channel = user_channels->choose(FLAGS_user_service);//获取通信信道
    ASSERT_TRUE(channel);
    yjz::SetUserAvatarReq req;
    req.set_request_id(yjz::uuid());
    req.set_user_id(uid);
    req.set_session_id("测试登录会话ID");
    req.set_avatar(avatar);
    yjz::SetUserAvatarRsp rsp;
    brpc::Controller cntl;
    yjz::UserService_Stub stub(channel.get());
    stub.SetUserAvatar(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    yjz::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);

    user_channels = std::make_shared<yjz::ServiceManager>();

    user_channels->declared(FLAGS_user_service);
    auto put_cb = std::bind(&yjz::ServiceManager::onServiceOnline, user_channels.get(), std::placeholders::_1, std::placeholders::_2);
    auto del_cb = std::bind(&yjz::ServiceManager::onServiceOffline, user_channels.get(), std::placeholders::_1, std::placeholders::_2);
    
    //2. 构造服务发现对象
    yjz::Discovery::ptr dclient = std::make_shared<yjz::Discovery>(FLAGS_etcd_host, FLAGS_base_service, put_cb, del_cb);
    
    reg_user("韩信", "123456");
    reg_user("赵云", "123456");
    reg_user("公孙离", "123456");
    reg_user("妲己", "123456");
    reg_user("孙策", "123456");
    // set_user_avatar("b778-6164f90b-0000", "猪爸爸头像数据");
    // set_user_avatar("e286-c9826104-0001", "猪妈妈头像数据");
    return 0;
}