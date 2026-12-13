#pragma once

#include <Arduino.h>
#include <DNSServer.h>
#include <WiFi.h>
#include <esp_http_server.h>
#include "rc_state.h"

namespace rclink {

class RcLinkServer {
 public:
  explicit RcLinkServer(RcState& state);

  bool begin();
  void stop();
  void poll(uint32_t nowMs);

 private:
  struct WsSession {
    RcLinkServer* server = nullptr;
    uint32_t sessionId = 0;
    uint32_t lastTelemPushMs = 0;
  };

  static esp_err_t onOpenSocket(httpd_handle_t hd, int fd);
  static void onFreeWsSession(void* ctx);
  static void onWiFiEvent(arduino_event_id_t event, arduino_event_info_t info);

  static bool readHeader(httpd_req_t* req, const char* name, char* buf, size_t len);
  static bool isCanonicalHost(httpd_req_t* req);
  static esp_err_t sendStatic(httpd_req_t* req, const char* status, const char* type,
                              const char* body, size_t len);
  static esp_err_t sendRedirect(httpd_req_t* req);

  static esp_err_t handleRoot(httpd_req_t* req);
  static esp_err_t handleCss(httpd_req_t* req);
  static esp_err_t handleJs(httpd_req_t* req);
  static esp_err_t handleFavicon(httpd_req_t* req);
  static esp_err_t handleCaptive(httpd_req_t* req);
  static esp_err_t handleWs(httpd_req_t* req);

  static esp_err_t sendWsText(httpd_req_t* req, const char* text, size_t len);
  size_t formatTelemetryJson(const char* typeTag, bool armed, bool armBlocked, uint32_t nowMs,
                             char* out, size_t outSize);

  RcState& state_;
  DNSServer dns_;
  httpd_handle_t httpServer_ = nullptr;
  httpd_handle_t wsServer_ = nullptr;
  wifi_event_id_t wifiEventId_ = 0;
  bool running_ = false;
  uint32_t lastRssiPollMs_ = 0;
};

}  // namespace rclink
