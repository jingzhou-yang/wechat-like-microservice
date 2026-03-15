#include "../../common/data_mysql.hpp"
#include "../../common/logger.hpp"
#include "../../odb/user.hxx"
#include <gflags/gflags.h>
#include "user-odb.hxx"

DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

void insert(yjz::UserTable &user)
{
    auto user1 = std::make_shared<yjz::User>("uid1", "昵称1", "123456");
    user.insert(user1);
    auto user2 = std::make_shared<yjz::User>("uid2", "123456789");
    user.insert(user2);
}
void update_desc(yjz::UserTable &user)
{
    auto u = user.select_by_id("uid2");
    u->description("哥是一个传说！");
    user.update(u);
}
void update(yjz::UserTable &user_tb)
{
    auto user = user_tb.select_by_nickname("昵称1");
    user->phone("1865558888");
    user_tb.update(user);
}
void select_users(yjz::UserTable &user_tb)
{
    std::vector<std::string> id_list = {"uid1", "uid2"};
    auto table = user_tb.select_multi_users(id_list);
    for (auto user : table)
    {
        std::cout << user.user_id() << std::endl;
    }
}

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    yjz::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);
    auto db = yjz::ODBFactory::create("root", "@yjz241107", "127.0.0.1", "yjz", "utf8", 0, 1);
    yjz::UserTable user(db);
    //insert(user);
    //update(user);
    select_users(user);
    return 0;
}