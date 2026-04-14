#ifndef ERRORHANDLE_H
#define ERRORHANDLE_H

#include <QObject>
#include<QString>
#include<QWidget>
#include<QMessageBox>
#include<QDebug>
#include<QDateTime>
#include<QFile> //文件句柄，写入日志
#include<QTextStream>
#include<QMutex> //保证多线程写日志
#include<QApplication>
#include<QFileInfo>


#ifdef _MSC_VER
#pragma execution_character_set("utf-8"); //MSCV下确保源文件按utf8解析
#endif

class ErrorHandle : public QObject //继承object基类，支持信号槽与QT对象生命周期
{
    Q_OBJECT
public:
    explicit ErrorHandle(QObject *parent = nullptr);

    ~ErrorHandle();

    //错误来源分类，便于在日志与弹窗中标识错误归属
    // 枚举定义 本质是int，即NetworkError=0
    enum ErrorType{
        NetworkError,
        ValidationError,
        FileError,
        ConfigError,
        UnknownError
    };

    //错误等级
    enum ErrorLevel{
        Info,
        Warning,
        Critical,
        Fatal
    };

    //功能：获取全局单例，首次调用时创建并初始化日志系统
    static ErrorHandle& instance();

    //功能：弹出消息框并记录日志，按照级别选择图标和标题
    void handleError(ErrorType type,ErrorLevel level,const QString &message,QWidget *parent=nullptr);

    //功能：仅记录日志，包含时间，级别，来源
    void logError(const QString &context,const QString &error,ErrorLevel level=Warning);

    //功能：设置/切换日志文件路径（追加），后续按日期/大小自动滚动
    void setLogFile(const QString &filename);

    //功能：开启/关闭日志写盘
    void setLoggingEnabled(bool enabled);

    //功能：错误来源枚举可读字符串
    static QString errorTypeToString(ErrorType type);

    //功能：错误等级枚举转可读字符串
    static QString errorLevelToString(ErrorLevel level);

    //单例模式应该禁止拷贝构造和赋值操作
    ErrorHandle(const ErrorHandle&) = delete;
    ErrorHandle& operator=(const ErrorHandle&) = delete;

private:
    QFile *logFile;
    QTextStream *logStream;
    QMutex logMutex;
    bool logggingEnabled;
    QString logPath;

    //功能：初始化，切换当前日志，创建目录和文件
    void initLogFile();

    //功能：持锁状态下写入日志行并刷新
    void wtiteToLog(const QString &message);

    //功能：按大小滚动日志文件
    void rollLog(qint64 maxBytes=5*1024*1024);

    //功能：按日期切换日志（需先持锁）
    void reopenForToday_unlocked();

};

//定义宏：统一日志格式与默认等级
#define LOG_ERROR(context,message) \
    ErrorHandle::instance().logError(context,message,ErrorHandle::Critical)

#define LOG_WARNING(context,message)\
    ErrorHandle::instance().logError(context,message,ErrorHandle::Warning)

#define LOG_INFO(context,message)\
    ErrorHandle::instance().logError(context,message,ErrorHandle::Info)

#define LOG_ERROR_DETAIL(type,level,message,parent)\
    ErrorHandle::instance().handleError(type,level,message,parent)



#endif // ERRORHANDLE_H
