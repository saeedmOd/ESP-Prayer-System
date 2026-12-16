// Authenticated (HTTP basic auth) web server: "/" small page, "/status" JSON, "/cmd?c=..." commands.
// Evaluation only: basic auth over plain HTTP is NOT a production design.
#include <stdio.h>
#include <string.h>

#include "esp_http_server.h"
#include "eval.h"
#include "mbedtls/base64.h"

static char s_expected_auth[128];

static const char PAGE[] =
    "<!doctype html><html><head><meta charset=utf-8><title>P3 eval</title></head><body>"
    "<h3>P3 evaluation firmware</h3><pre id=s>loading</pre>"
    "<script>async function t(){try{const r=await fetch('/status');"
    "document.getElementById('s').textContent=JSON.stringify(await r.json(),null,1);}catch(e){}}"
    "setInterval(t,1000);t();</script></body></html>";

static bool authorised(httpd_req_t *req)
{
    char header[128];
    atomic_fetch_add(&g_counters.http_requests, 1);
    if (httpd_req_get_hdr_value_str(req, "Authorization", header, sizeof(header)) == ESP_OK &&
        strcmp(header, s_expected_auth) == 0) {
        return true;
    }
    atomic_fetch_add(&g_counters.http_auth_failures, 1);
    httpd_resp_set_status(req, "401 Unauthorized");
    httpd_resp_set_hdr(req, "WWW-Authenticate", "Basic realm=\"p3\"");
    httpd_resp_send(req, NULL, 0);
    return false;
}

static esp_err_t page_handler(httpd_req_t *req)
{
    if (!authorised(req)) {
        return ESP_OK;
    }
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, PAGE, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t status_handler(httpd_req_t *req)
{
    if (!authorised(req)) {
        return ESP_OK;
    }
    char json[768];
    metrics_status_json(json, sizeof(json));
    httpd_resp_set_type(req, "application/json");
    return httpd_resp_send(req, json, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t cmd_handler(httpd_req_t *req)
{
    if (!authorised(req)) {
        return ESP_OK;
    }
    char query[96];
    char command[64] = {0};
    if (httpd_req_get_url_query_str(req, query, sizeof(query)) != ESP_OK ||
        httpd_query_key_value(query, "c", command, sizeof(command)) != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "missing c");
        return ESP_OK;
    }
    for (char *p = command; *p; p++) {
        if (*p == '+') {
            *p = ' ';  // allow "ballast+64"
        }
    }
    const char *reply = commands_execute(command);
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_send(req, reply, HTTPD_RESP_USE_STRLEN);
}

void web_start(void)
{
    char credentials[96];
    snprintf(credentials, sizeof(credentials), "%s:%s", CONFIG_P3_WEB_USER, CONFIG_P3_WEB_PASSWORD);
    size_t encoded_len = 0;
    strcpy(s_expected_auth, "Basic ");
    mbedtls_base64_encode((unsigned char *)s_expected_auth + 6, sizeof(s_expected_auth) - 6, &encoded_len,
                          (const unsigned char *)credentials, strlen(credentials));
    s_expected_auth[6 + encoded_len] = '\0';

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.max_open_sockets = 7;
    config.lru_purge_enable = true;
    config.stack_size = 6144;
    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) != ESP_OK) {
        eval_event("web", "start_failed");
        return;
    }
    httpd_uri_t page = {.uri = "/", .method = HTTP_GET, .handler = page_handler};
    httpd_uri_t status = {.uri = "/status", .method = HTTP_GET, .handler = status_handler};
    httpd_uri_t cmd = {.uri = "/cmd", .method = HTTP_GET, .handler = cmd_handler};
    httpd_register_uri_handler(server, &page);
    httpd_register_uri_handler(server, &status);
    httpd_register_uri_handler(server, &cmd);
    eval_event("web", "started");
}
