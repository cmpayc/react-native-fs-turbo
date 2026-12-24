//
//  RNFSTurboPlatformHelper.h
//  react-native-fs-turbo
//
//  Created by Sergei Kazakov on 03.08.24.
//

#pragma once

#include <chrono>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <thread>

#ifdef __OBJC__
#import <Foundation/Foundation.h>
#endif

namespace cmpayc::rnfsturbo {

typedef std::function<void (int jobId, int statusCode, double bytesWritten)> RNFSTurboCompleteDownloadCallback;

typedef std::function<void (int jobId, const char* errorCode, const char* errorMessage)> RNFSTurboErrorCallback;

typedef std::function<void (int jobId, int statusCode, double contentLength, std::map<std::string, std::string> headers)> RNFSTurboBeginDownloadCallback;

typedef std::function<void (int jobId, double contentLength, double bytesWritten)> RNFSTurboProgressDownloadCallback;

typedef std::function<void (int jobId)> RNFSTurboResumableDownloadCallback;

typedef std::function<void (int jobId, int statusCode, std::map<std::string, std::string> headers, const char* body)> RNFSTurboCompleteUploadCallback;

typedef std::function<void (int jobId)> RNFSTurboBeginUploadCallback;

typedef std::function<void (int jobId, double totalBytesExpectedToSend, double totalBytesSent)> RNFSTurboProgressUploadCallback;

typedef std::function<void (int jobId, std::string path)> RNFSTurboScanCallback;

typedef std::function<void ()> RNFSTurboAssetCompleteCallback;

typedef std::function<void (std::string errorMessage)> RNFSTurboAssetErrorCallback;

struct ReadDirItem {
  std::string name;
  std::string path;
  double size;
  bool isDirectory;
};

struct UploadFileItem {
  std::string name;
  std::string filename;
  std::string filepath;
  std::string filetype;
};

struct FSInfo {
  unsigned long long totalSpace;
  unsigned long long freeSpace;
  std::optional<unsigned long long> totalSpaceEx;
  std::optional<unsigned long long> freeSpaceEx;
};

struct DownloadCallbacks {
  RNFSTurboCompleteDownloadCallback completeCallback;
  RNFSTurboErrorCallback errorCallback;
  RNFSTurboBeginDownloadCallback beginCallback;
  RNFSTurboProgressDownloadCallback progressCallback;
  RNFSTurboResumableDownloadCallback resumableCallback;
};

struct UploadCallbacks {
  RNFSTurboCompleteUploadCallback completeCallback;
  RNFSTurboErrorCallback errorCallback;
  RNFSTurboBeginUploadCallback beginCallback;
  RNFSTurboProgressUploadCallback progressCallback;
};

class RNFSTurboPlatformHelper {
public:
  static inline int jobId{0};
#ifdef __ANDROID__
public:
  RNFSTurboPlatformHelper(JNIEnv *env);
  static inline std::map<int, DownloadCallbacks> downloadCallbacks;
  static inline std::map<int, UploadCallbacks> uploadCallbacks;
  static inline std::map<int, RNFSTurboScanCallback> scanCallbacks;
  static inline std::mutex callbacksMutex;
private:
  JNIEnv *jniEnv;
  jobject jniObj;
#endif
#ifdef __APPLE__
public:
  RNFSTurboPlatformHelper();
  static inline NSMutableDictionary* downloaders;
  static inline NSMutableDictionary* uuids;
  static inline NSMutableDictionary* uploaders;
#endif
public:
  std::vector<ReadDirItem> readDirAssets(const char* dirPath);

  std::string readFileAssetsOrRes(const char* filePath, bool isRes);

  void copyFileAssetsOrRes(const char* filePath, const char* destPath, bool isRes);

  bool existsAssetsOrRes(const char* filePath, bool isRes);

  void copyAssetsFileIOS(
    const char* imageUri,
    const char* destPath,
    int width,
    int height,
    float scale,
    float compression,
    const char* resizeMode,
    bool isAsync,
    RNFSTurboAssetCompleteCallback completeCallback,
    RNFSTurboAssetErrorCallback errorCallback
  );

  void copyAssetsVideoIOS(
    const char* videoUri,
    const char* destPath,
    bool isAsync,
    RNFSTurboAssetCompleteCallback completeCallback,
    RNFSTurboAssetErrorCallback errorCallback
  );

  void downloadFile(
    int jobId,
    const char* fromUrl,
    const char* toFile,
    std::map<std::string, std::string> headers,
    bool background,
    bool discretionary,
    bool cacheable,
    int progressInterval,
    float progressDivider,
    int connectionTimeout,
    int readTimeout,
    int backgroundTimeout,
    RNFSTurboCompleteDownloadCallback completeCallback,
    RNFSTurboErrorCallback errorCallback,
    std::optional<RNFSTurboBeginDownloadCallback> beginCallback = std::nullopt,
    std::optional<RNFSTurboProgressDownloadCallback> progressCallback = std::nullopt,
    std::optional<RNFSTurboResumableDownloadCallback> resumableCallback = std::nullopt
  );

  void stopDownload(int jobId);

  void resumeDownload(int jobId);

  bool isResumable(int jobId);
  
  void completeHandlerIOS(int jobId);
  
  void uploadFiles(
    int jobId,
    const char* toUrl,
    bool binaryStreamOnly,
    UploadFileItem files[],
    int filesNum,
    std::map<std::string, std::string> headers,
    std::map<std::string, std::string> fields,
    const char* method,
    RNFSTurboCompleteUploadCallback completeCallback,
    RNFSTurboErrorCallback errorCallback,
    std::optional<RNFSTurboBeginUploadCallback> beginCallback = std::nullopt,
    std::optional<RNFSTurboProgressUploadCallback> progressCallback = std::nullopt
  );
  
  void stopUpload(int jobId);
  
  FSInfo getFSInfo();

  void scanFile(int jobId, const char* path, RNFSTurboScanCallback scanCallback);

  std::vector<std::string> getAllExternalFilesDirs();
  
  const char* pathForGroup(const char* groupIdentifier);
  
  void setResourceValue(const char* path, const char* optionType, const char* optionValue);
};

}
