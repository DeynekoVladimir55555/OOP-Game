#ifndef LOGGER_SYSTEM_H
#define LOGGER_SYSTEM_H
#include <string>
#include "FileLogger.h"

namespace Utils{
    inline const std::string INFO_LOG_FILE = "info.log";
    inline const std::string ERR_LOG_FILE = "err.log";
    inline const std::string LOG_FILE = "log.log";

    enum LogLevels{
        NONE = 0,
        PROG_INFO = 1,
        GAME_INFO = 1 << 1,
        PROG_ERR = 1 << 2,
        GAME_ERR = 1 << 3,
        ALL = PROG_INFO | GAME_INFO | PROG_ERR | GAME_ERR
    };

    template <bool separate_log = false>
    class LoggerSystem{
        FileLogger* info_logger;
        FileLogger* err_logger;
        int log_level = ALL;

        LoggerSystem(){
            if constexpr (separate_log){
                info_logger = new FileLogger(INFO_LOG_FILE);
                err_logger = new FileLogger(ERR_LOG_FILE);
            }
            else{
                info_logger = new FileLogger(LOG_FILE);
                err_logger = info_logger;
            }
        }

        ~LoggerSystem(){
            if constexpr (separate_log){
                delete info_logger;
                delete err_logger;
            }
            else{
                delete info_logger;
            }
        }

    public:
        LoggerSystem(const LoggerSystem&) = delete;
        LoggerSystem& operator=(const LoggerSystem&) = delete;
        static LoggerSystem<separate_log>& get_instance(){
            static LoggerSystem instance;
            return instance;
        }

        void set_log_level(int level){
            log_level = level;
        }

        void info_log(const std::string& info){
            if (log_level & PROG_INFO){
                info_logger->log("[PROG_INFO]", info);
            }
        }

        void err_log(const std::string& err){
            if (log_level & PROG_ERR){
                err_logger->log("[PROG_ERR]", err);
            }
        }

        void game_info_log(const std::string& game_info){
            if (log_level & GAME_INFO){
                info_logger->log("[GAME_INFO]", game_info);
            }
        }

        void game_err_log(const std::string& game_err){
            if (log_level & GAME_ERR){
                err_logger->log("[GAME_ERR]", game_err);
            }
        }
    };

    inline auto& log = LoggerSystem<false>::get_instance();
}
#endif