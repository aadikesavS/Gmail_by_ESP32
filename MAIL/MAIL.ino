#include <WiFi.h>
#include <ESP_Mail_Client.h>

#define WIFI_SSID "<YOUR_WIFI_NAME>"
#define WIFI_PASSWORD "<YOUR_WIFI_PASSWORD>"

#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465

#define AUTHOR_EMAIL "<SENDER_EMAIL>"
#define AUTHOR_PASSWORD "<GOOGLE_APP_PASSWORD>"

#define RECIPIENT_EMAIL "<RECIPIENT_EMAIL>"

SMTPSession smtp;

// Callback function
void smtpCallback(SMTP_Status status);

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\nWi-Fi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Configure SMTP Session
  Session_Config config;

  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;

  config.login.email = AUTHOR_EMAIL;
  config.login.password = AUTHOR_PASSWORD;

  config.time.ntp_server = "pool.ntp.org";
  config.time.gmt_offset = 5.5 * 3600;
  config.time.day_light_offset = 0;

  // Create Email Message
  SMTP_Message message;

  message.sender.name = "ESP32 IoT Mailer";
  message.sender.email = AUTHOR_EMAIL;

  message.subject = "ESP32 Email Notification";
  message.addRecipient("Recipient", RECIPIENT_EMAIL);

  String emailText =
      "Hello,\n\n"
      "This email was sent automatically from an ESP32 using Gmail SMTP.\n\n"
      "Project: ESP32 Gmail Notification System\n"
      "Status: Email sent successfully.\n\n"
      "Regards,\n"
      "ESP32";

  message.text.content = emailText.c_str();
  message.text.charSet = "utf-8";
  message.text.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

  
  smtp.callback(smtpCallback);

  // Connect to SMTP Server
  if (!smtp.connect(&config)) {
    Serial.println("SMTP Connection Failed!");
    Serial.println(smtp.errorReason());
    return;
  }

  
  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Error Sending Email");
    Serial.println(smtp.errorReason());
  }
}

void loop() {

}

void smtpCallback(SMTP_Status status) {
  Serial.println(status.info());

  if (status.success()) {
    Serial.println("================================");
    Serial.println("Email Sent Successfully!");
    Serial.println("================================");
  } else {
    Serial.println("================================");
    Serial.println("Email Sending Failed!");
    Serial.println("================================");
  }
}