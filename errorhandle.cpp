#include "errorhandle.h"
#include<QDir>
#include<QStandardPaths>
ErrorHandle::ErrorHandle(QObject *parent) : QObject(parent),
    logFile(nullptr),
    logStream(nullptr),
    logggingEnabled(true),  // 默认启用日志
    logPath("")
{
    qDebug() << "ErrorHandle 构造函数被调用";
    initLogFile();
}
ErrorHandle::~ErrorHandle(){
    if(logStream){
        delete logStream;
    }
    if(logFile){
        logFile->close();
        delete logFile;
    }
}


//功能：获取全局单例，首调时创建并初始化日志
ErrorHandle& ErrorHandle::instance(){
    static ErrorHandle instance;
    return instance;
}

//功能：弹出消息框并记录日志，按照级别选择图标和标题
void ErrorHandle::handleError(ErrorType type,ErrorLevel level,const QString &message,QWidget *parent){
    //先写日志，context取错误类型
    QString context=errorTypeToString(type);
    logError(context,message,level);


    //根据级别选择图标和标题
    QMessageBox::Icon icon;
    QString title;
    switch(level){
    case Info:
        icon=QMessageBox::Information;
        title="信息";
        break;
    case Warning:
        icon=QMessageBox::Warning;
        title="警告";
        break;
    case Critical:
        icon=QMessageBox::Critical;
        title="错误";
        break;
    case Fatal:
        icon=QMessageBox::Critical;
        title="严重错误";
        break;
    }

    //以父窗口作为归属，避免顶层无父窗口导致窗口乱序
    QMessageBox msgBox(parent);
    msgBox.setIcon(icon);
    msgBox.setWindowTitle(title);
    msgBox.setText(message);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();

    //fatal级别错误关闭主窗口
    if(level==Fatal){
        QApplication::quit();
    }

}

//功能：仅记录日志，包含时间，级别，来源
void ErrorHandle::logError(const QString &context,const QString &error,ErrorLevel level){
    //未关闭字节流或不启用日志时，退出
    if(!logggingEnabled || !logStream){
        return;
    }

    QMutexLocker locker(&logMutex); //保护日志写入的互斥
    reopenForToday_unlocked(); //按日期判断是否切换
    rollLog(); //按大小判断是否滚动


    QString timestamp=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString levelStr=errorLevelToString(level);

    //统一日志格式：[时间][级别][来源] 内容
    QString logMessage=QString("[%1][%2][%3] %4")
            .arg(timestamp)
            .arg(levelStr)
            .arg(context)
            .arg(error);

    wtiteToLog(logMessage);   //持锁写入
}

//功能：设置/切换日志文件路径（追加），后续按日期/大小自动滚动
void ErrorHandle::setLogFile(const QString &filename){
    QMutexLocker locker(&logMutex);

    //已有流/文件，先释放
    if(logStream){
        delete logStream;
        logStream=nullptr;
    }
    if(logFile){
        logFile->close();
        delete logFile;
        logFile=nullptr;
    }

    //尝试打开新的日志文件
    logFile=new QFile(filename);
    if(logFile->open(QIODevice::WriteOnly | QIODevice::Append)){
        logStream=new QTextStream(logFile);
        logPath=filename;

#if QT_VERSION < QT_VERSION_CHECK(6,0,0)
        logStream->setCodec("UTF-8");
#else
        logStream.setEncoding(QStringConverter::Utf8);
#endif
    }
    else{
        delete logFile;
        logFile=nullptr;
        qWarning()<<"无法打开日志文件："<<filename;
    }
}

//功能：错误来源枚举可读字符串
QString ErrorHandle::errorTypeToString(ErrorType type){
    switch (type) {
    case NetworkError:
        return "NetworkError";
    case ValidationError:
        return "ValidationError";
    case FileError:
        return "FileError";
    case ConfigError:
        return "ConfigError";
    case UnknownError:
        return "UnknownError";
    default:
        return "UnknownError";
    }
}

//功能：错误等级枚举转可读字符串
QString ErrorHandle::errorLevelToString(ErrorLevel level){
    switch (level) {
    case Info:
        return "Info";
    case Warning:
        return "Warning";
    case Critical:
        return "Critical";
    case Fatal:
        return "Fatal";
    }
}


//功能：持锁状态下写入日志行并刷新
void ErrorHandle::wtiteToLog(const QString &message){
    if(logStream){
        *logStream<<message<<"\n";
        logStream->flush(); //显示刷新，确保立即落盘
    }
}

//功能：按大小滚动日志文件
void ErrorHandle::rollLog(qint64 maxBytes){
    if(logPath.isEmpty() || !logFile){
        return;
    }

    if(logFile->size() < maxBytes) return;

    //生成带时间戳的滚动文件名
    QString timeSuffix=QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString rolled=logPath;
    rolled.replace(".log",QString("_%1.log").arg(timeSuffix));

    logStream->flush();
    logFile->close();
    QFile::rename(logPath,rolled);

    //释放旧指针
    delete logStream;
    delete logFile;
    logStream=nullptr;
    logFile=nullptr;

    setLogFile(logPath);
}

//功能：按日期切换日志（需先持锁） 1.查有无logpath log 2.业务逻辑 3.文件，文件流刷新 4.释放旧指针
void ErrorHandle::reopenForToday_unlocked(){
    if(logPath.isEmpty()){
        return;
    }
    QString today=QDate::currentDate().toString("yyMMdd");
    if(logPath.contains(today)){
        return;
    }

    QString appDataPath=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appDataPath); //确保目录存在
    QString newPath = QString("%1/%2.log").arg(appDataPath).arg(today);

    logStream->flush();
    logFile->close();


    //释放旧指针
    delete logStream;
    delete logFile;
    logStream=nullptr;
    logFile=nullptr;

    setLogFile(newPath);
}

//功能：开启/关闭日志写盘
void ErrorHandle::setLoggingEnabled(bool enabled){
    logggingEnabled=enabled;
}

//功能：初始化，切换当前日志，创建目录和文件
void ErrorHandle::initLogFile(){
    //日志目录
    QString appDataPath=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appDataPath);
    qDebug()<<appDataPath;
    // 日志文件名：按日期分片
    QString today = QDate::currentDate().toString("yyMMdd");

    QString Path = QString("%1/%2.log").arg(appDataPath).arg(today);
    qDebug() <<"Sdasdasdsadsadsadsadsa";
    qDebug() << "尝试创建日志文件:" << Path;
    setLogFile(Path);

    //写入启动标记，便于分隔进程启动
    if(logStream){
        wtiteToLog("===TCPandUDP启动===");
    }

}
