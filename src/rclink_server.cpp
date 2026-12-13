#include "rclink_server.h"

#include <WiFi.h>
#include <esp_wifi.h>
#include <lwip/sockets.h>
#include <new>
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "web_assets.h"

namespace rclink {

RcLinkServer::RcLinkServer(RcState& state) : state_(state) {}

void RcLinkServer::onWiFiEvent(arduino_event_id_t event, arduino_event_info_t info) {
  if (!ENABLE_USB_DEBUG_LOG || !Serial) return;
  if (event == ARDUINO_EVENT_WIFI_AP_STACONNECTED) {
    const auto& sta = info.wifi_ap_staconnected;
    Serial.printf("[WiFi] STA connected: %02X:%02X:%02X:%02X:%02X:%02X aid=%u\n", sta.mac[0],
                  sta.mac[1], sta.mac[2], sta.mac[3], sta.mac[4], sta.mac[5],
                  static_cast<unsigned>(sta.aid));
  } else if (event == ARDUINO_EVENT_WIFI_AP_STADISCONNECTED) {
    const auto& sta = info.wifi_ap_stadisconnected;
    Serial.printf("[WiFi] STA disconnected: %02X:%02X:%02X:%02X:%02X:%02X aid=%u\n", sta.mac[0],
                  sta.mac[1], sta.mac[2], sta.mac[3], sta.mac[4], sta.mac[5],
                  static_cast<unsigned>(sta.aid));
  }
}

bool RcLinkServer::begin() {
  stop();

  const IPAddress ip(WIFI_AP_IP_OCTETS[0], WIFI_AP_IP_OCTETS[1], WIFI_AP_IP_OCTETS[2],
                     WIFI_AP_IP_OCTETS[3]);
  const IPAddress mask(255, 255, 255, 0);

  wifiEventId_ = WiFi.onEvent(onWiFiEvent);

  WiFi.persistent(false);
  if (!WiFi.mode(WIFI_AP)) return false;
  if (!WiFi.softAPConfig(ip, ip, mask)) {
    stop();
    return false;
  }
  if (!WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONN)) {
    stop();
    return false;
  }
  WiFi.setSleep(false);
  WiFi.setTxPower(WIFI_AP_TX_POWER);

  if (!dns_.start(53, "*", ip)) {
    stop();
    return false;
  }

  // 1. Port 80 HTTP server: static assets + Captive Portal redirects (always Connection: close)
  httpd_config_t httpConfig = HTTPD_DEFAULT_CONFIG();
  httpConfig.server_port = HTTP_SERVER_PORT;
  httpConfig.ctrl_port = 32768;
  httpConfig.task_priority = tskIDLE_PRIORITY + 5;
  httpConfig.max_uri_handlers = 6;
  httpConfig.max_open_sockets = 5;
  httpConfig.lru_purge_enable = true;
  httpConfig.stack_size = 5120;
  httpConfig.recv_wait_timeout = 1;
  httpConfig.send_wait_timeout = 1;
  httpConfig.uri_match_fn = httpd_uri_match_wildcard;
  httpConfig.open_fn = onOpenSocket;

  if (httpd_start(&httpServer_, &httpConfig) != ESP_OK) {
    stop();
    return false;
  }

  httpd_uri_t rootRoute = {};
  rootRoute.uri = "/";
  rootRoute.method = HTTP_GET;
  rootRoute.handler = handleRoot;
  rootRoute.user_ctx = this;

  httpd_uri_t cssRoute = {};
  cssRoute.uri = "/app.css";
  cssRoute.method = HTTP_GET;
  cssRoute.handler = handleCss;
  cssRoute.user_ctx = this;

  httpd_uri_t jsRoute = {};
  jsRoute.uri = "/app.js";
  jsRoute.method = HTTP_GET;
  jsRoute.handler = handleJs;
  jsRoute.user_ctx = this;

  httpd_uri_t faviconRoute = {};
  faviconRoute.uri = "/favicon.ico";
  faviconRoute.method = HTTP_GET;
  faviconRoute.handler = handleFavicon;
  faviconRoute.user_ctx = this;

  httpd_uri_t captiveRoute = {};
  captiveRoute.uri = "/*";
  captiveRoute.method = HTTP_GET;
  captiveRoute.handler = handleCaptive;
  captiveRoute.user_ctx = this;

  const bool httpOk = (httpd_register_uri_handler(httpServer_, &rootRoute) == ESP_OK) &&
                      (httpd_register_uri_handler(httpServer_, &cssRoute) == ESP_OK) &&
                      (httpd_register_uri_handler(httpServer_, &jsRoute) == ESP_OK) &&
                      (httpd_register_uri_handler(httpServer_, &faviconRoute) == ESP_OK) &&
                      (httpd_register_uri_handler(httpServer_, &captiveRoute) == ESP_OK);
  if (!httpOk) {
    stop();
    return false;
  }

  // 2. Port 81 dedicated WebSocket server: isolated from port-80 captive portal traffic
  httpd_config_t wsConfig = HTTPD_DEFAULT_CONFIG();
  wsConfig.server_port = WS_SERVER_PORT;
  wsConfig.ctrl_port = 32769;
  wsConfig.task_priority = tskIDLE_PRIORITY + 6;
  wsConfig.max_uri_handlers = 2;
  wsConfig.max_open_sockets = 3;
  wsConfig.lru_purge_enable = true;
  wsConfig.stack_size = 4608;
  wsConfig.recv_wait_timeout = 1;
  wsConfig.send_wait_timeout = 1;
  wsConfig.open_fn = onOpenSocket;

  if (httpd_start(&wsServer_, &wsConfig) != ESP_OK) {
    stop();
    return false;
  }

  httpd_uri_t wsRoute = {};
  wsRoute.uri = "/ws";
  wsRoute.method = HTTP_GET;
  wsRoute.handler = handleWs;
  wsRoute.user_ctx = this;
  wsRoute.is_websocket = true;
  wsRoute.handle_ws_control_frames = false;

  if (httpd_register_uri_handler(wsServer_, &wsRoute) != ESP_OK) {
    stop();
    return false;
  }

  running_ = true;
  lastRssiPollMs_ = millis();
  return true;
}

void RcLinkServer::stop() {
  if (wsServer_) {
    httpd_stop(wsServer_);
    wsServer_ = nullptr;
  }
  if (httpServer_) {
    httpd_stop(httpServer_);
    httpServer_ = nullptr;
  }
  dns_.stop();
  if (wifiEventId_ != 0) {
    WiFi.removeEvent(wifiEventId_);
    wifiEventId_ = 0;
  }
  if (running_) {
    WiFi.softAPdisconnect(true);
  }
  running_ = false;
}

void RcLinkServer::poll(uint32_t nowMs) {
  if (!running_) return;
  dns_.processNextRequest();
  state_.tick(nowMs);

  if (static_cast<uint32_t>(nowMs - lastRssiPollMs_) >= STA_RSSI_POLL_INTERVAL_MS) {
    lastRssiPollMs_ = nowMs;
    wifi_sta_list_t staList = {};
    if (esp_wifi_ap_get_sta_list(&staList) == ESP_OK && staList.num > 0) {
      state_.setWifiRssi(staList.sta[0].rssi);
    }
  }
}

esp_err_t RcLinkServer::onOpenSocket(httpd_handle_t, int fd) {
  const int nodelay = 1;
  setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &nodelay, sizeof(nodelay));
  return ESP_OK;
}

void RcLinkServer::onFreeWsSession(void* ctx) {
  auto* sess = static_cast<WsSession*>(ctx);
  if (!sess) return;
  if (ENABLE_USB_DEBUG_LOG && Serial) {
    Serial.printf("[WS] Session closed id=%lu\n", static_cast<unsigned long>(sess->sessionId));
  }
  if (sess->server && sess->sessionId != 0) {
    sess->server->state_.releaseSession(sess->sessionId);
  }
  delete sess;
}

bool RcLinkServer::readHeader(httpd_req_t* req, const char* name, char* buf, size_t len) {
  if (!buf || len == 0) return false;
  buf[0] = '\0';
  const size_t hdrLen = httpd_req_get_hdr_value_len(req, name);
  if (hdrLen == 0) return true;
  if (hdrLen >= len) return false;
  return httpd_req_get_hdr_value_str(req, name, buf, len) == ESP_OK;
}

bool RcLinkServer::isCanonicalHost(httpd_req_t* req) {
  char host[40];
  if (!readHeader(req, "Host", host, sizeof(host))) return false;
  return (strcmp(host, "192.168.4.1") == 0) || (strcmp(host, "192.168.4.1:80") == 0);
}

esp_err_t RcLinkServer::sendStatic(httpd_req_t* req, const char* status, const char* type,
                                   const char* body, size_t len) {
  httpd_resp_set_status(req, status);
  httpd_resp_set_type(req, type);
  // Close HTTP sockets immediately so background OS/browser probes never occupy socket slots
  httpd_resp_set_hdr(req, "Connection", "close");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  httpd_resp_set_hdr(req, "X-Content-Type-Options", "nosniff");
  httpd_resp_set_hdr(req, "Referrer-Policy", "no-referrer");
  httpd_resp_set_hdr(
      req, "Content-Security-Policy",
      "default-src 'none'; script-src 'self'; style-src 'self'; "
      "connect-src 'self' ws://192.168.4.1:81 ws:; "
      "img-src data:; base-uri 'none'; frame-ancestors 'none'; form-action 'none'");
  return httpd_resp_send(req, body, len ? static_cast<ssize_t>(len) : HTTPD_RESP_USE_STRLEN);
}

esp_err_t RcLinkServer::sendRedirect(httpd_req_t* req) {
  httpd_resp_set_hdr(req, "Location", "http://192.168.4.1/");
  return sendStatic(req, "302 Found", "text/plain", "", 0);
}

esp_err_t RcLinkServer::handleRoot(httpd_req_t* req) {
  if (!isCanonicalHost(req)) return sendRedirect(req);
  return sendStatic(req, "200 OK", "text/html; charset=utf-8", WEB_HTML, sizeof(WEB_HTML) - 1);
}

esp_err_t RcLinkServer::handleCss(httpd_req_t* req) {
  if (!isCanonicalHost(req)) return sendRedirect(req);
  return sendStatic(req, "200 OK", "text/css; charset=utf-8", WEB_CSS, sizeof(WEB_CSS) - 1);
}

esp_err_t RcLinkServer::handleJs(httpd_req_t* req) {
  if (!isCanonicalHost(req)) return sendRedirect(req);
  return sendStatic(req, "200 OK", "application/javascript; charset=utf-8", WEB_JS,
                    sizeof(WEB_JS) - 1);
}

esp_err_t RcLinkServer::handleFavicon(httpd_req_t* req) {
  if (!isCanonicalHost(req)) return sendRedirect(req);
  return sendStatic(req, "404 Not Found", "text/plain", "", 0);
}

esp_err_t RcLinkServer::handleCaptive(httpd_req_t* req) {
  return sendRedirect(req);
}

esp_err_t RcLinkServer::sendWsText(httpd_req_t* req, const char* text, size_t len) {
  httpd_ws_frame_t resp = {};
  resp.final = true;
  resp.fragmented = false;
  resp.type = HTTPD_WS_TYPE_TEXT;
  resp.payload = reinterpret_cast<uint8_t*>(const_cast<char*>(text));
  resp.len = len;
  return httpd_ws_send_frame(req, &resp);
}

size_t RcLinkServer::formatTelemetryJson(const char* typeTag, bool armed, bool armBlocked,
                                         uint32_t nowMs, char* out, size_t outSize) {
  bool fcAlive = false;
  const FcTelemetry telem = state_.getTelemetry(nowMs, fcAlive);
  uint8_t lq = 0;
  uint8_t rssiMag = 50;
  bool currentArmed = false;
  state_.getLinkMetrics(nowMs, lq, rssiMag, currentArmed);

  const int voltageField = (fcAlive && telem.validBattery) ? static_cast<int>(telem.voltageDeciV) : -1;
  const int currentField = (fcAlive && telem.validBattery) ? static_cast<int>(telem.currentDeciA) : 0;
  const unsigned long mahField = (fcAlive && telem.validBattery) ? static_cast<unsigned long>(telem.capacityMah) : 0ul;
  const int pctField = (fcAlive && telem.validBattery) ? static_cast<int>(telem.remainingPct) : 0;
  const char* modeStr = (fcAlive && telem.validMode) ? telem.flightMode : "";

  const int n = snprintf(
      out, outSize,
      R"({"t":"%s","v":%d,"c":%d,"m":%lu,"p":%d,"fm":"%s","fc":%d,"lq":%u,"rs":%u,"arm":%d,"blk":%d})",
      typeTag, voltageField, currentField, mahField, pctField, modeStr, fcAlive ? 1 : 0,
      static_cast<unsigned>(lq), static_cast<unsigned>(rssiMag), armed ? 1 : 0,
      armBlocked ? 1 : 0);
  if (n <= 0) return 0;
  return (static_cast<size_t>(n) >= outSize) ? (outSize - 1) : static_cast<size_t>(n);
}

esp_err_t RcLinkServer::handleWs(httpd_req_t* req) {
  auto* self = static_cast<RcLinkServer*>(req->user_ctx);
  if (!self) return ESP_FAIL;

  // WebSocket HTTP upgrade handshake
  if (req->method == HTTP_GET) {
    auto* sess = new (std::nothrow) WsSession();
    if (!sess) return ESP_ERR_NO_MEM;
    sess->server = self;
    req->sess_ctx = sess;
    req->free_ctx = onFreeWsSession;
    if (ENABLE_USB_DEBUG_LOG && Serial) {
      Serial.printf("[WS] Handshake OK fd=%d\n", httpd_req_to_sockfd(req));
    }
    return ESP_OK;
  }

  auto* sess = static_cast<WsSession*>(req->sess_ctx);
  if (!sess) return ESP_FAIL;

  httpd_ws_frame_t pkt = {};
  esp_err_t ret = httpd_ws_recv_frame(req, &pkt, 0);
  if (ret != ESP_OK) return ret;

  if (pkt.len > 128) return ESP_FAIL;

  uint8_t buf[129] = {};
  pkt.payload = buf;
  if (pkt.len > 0) {
    ret = httpd_ws_recv_frame(req, &pkt, pkt.len);
    if (ret != ESP_OK) return ret;
  }
  buf[pkt.len] = '\0';

  if (pkt.type != HTTPD_WS_TYPE_TEXT || pkt.len == 0) {
    return ESP_OK;
  }

  // Refresh LRU counter so active control socket is never purged
  const int fd = httpd_req_to_sockfd(req);
  if (fd >= 0) {
    httpd_sess_update_lru_counter(req->handle, fd);
  }

  const uint32_t nowMs = millis();

  // Hello / Claim single-owner control lease
  if (pkt.len == 1 && buf[0] == 'H') {
    if (sess->sessionId == 0) {
      sess->sessionId = self->state_.claimSession(nowMs);
    }
    if (sess->sessionId == 0) {
      static constexpr char kBusy[] = R"({"t":"busy"})";
      return sendWsText(req, kBusy, sizeof(kBusy) - 1);
    }
    if (ENABLE_USB_DEBUG_LOG && Serial) {
      Serial.printf("[WS] Claimed session id=%lu\n", static_cast<unsigned long>(sess->sessionId));
    }
    char reply[160];
    const size_t len = self->formatTelemetryJson("ok", false, false, nowMs, reply, sizeof(reply));
    sess->lastTelemPushMs = nowMs;
    return sendWsText(req, reply, len);
  }

  // Explicit Release
  if (pkt.len == 1 && buf[0] == 'R') {
    if (sess->sessionId != 0) {
      self->state_.releaseSession(sess->sessionId);
      sess->sessionId = 0;
    }
    return ESP_OK;
  }

  // Control frame: "C,<seq>,<roll>,<pitch>,<thr>,<yaw>,<arm>,<mode3>,<auxMask>,<sl1>,<sl2>"
  if (buf[0] == 'C' && pkt.len >= 20) {
    if (sess->sessionId == 0) {
      static constexpr char kBusy[] = R"({"t":"busy"})";
      return sendWsText(req, kBusy, sizeof(kBusy) - 1);
    }

    RcControlFrame frame;
    if (!RcState::parseControlFrame(reinterpret_cast<const char*>(buf), pkt.len, frame)) {
      return ESP_OK;
    }

    bool armed = false;
    bool armBlocked = false;
    if (!self->state_.acceptControl(sess->sessionId, frame, nowMs, armed, armBlocked)) {
      if (ENABLE_USB_DEBUG_LOG && Serial) {
        Serial.printf("[WS] acceptControl rejected id=%lu seq=%lu\n",
                      static_cast<unsigned long>(sess->sessionId),
                      static_cast<unsigned long>(frame.seq));
      }
      self->state_.releaseSession(sess->sessionId);
      sess->sessionId = 0;
      return ESP_FAIL;
    }

    if (frame.seq == 1 || armBlocked ||
        static_cast<uint32_t>(nowMs - sess->lastTelemPushMs) >= TELEM_PUSH_INTERVAL_MS) {
      char reply[160];
      const size_t len =
          self->formatTelemetryJson("tm", armed, armBlocked, nowMs, reply, sizeof(reply));
      sess->lastTelemPushMs = nowMs;
      return sendWsText(req, reply, len);
    }
  }

  return ESP_OK;
}

}  // namespace rclink
