#include <Arduino.h>
#include "DisplayManager.h"
#include "S3AppController.h"

DisplayManager display;
S3AppController app;

// متغيرات المحاكاة
unsigned long lastSimTime = 0;
int simStep = 0;

void simulateBackend() {
    // لو السيستم مشغول في جلسة أو تبريد، منعملش محاكاة عشان منبوظش الدنيا
    if (!app.isIdle()) {
        simStep = 0; // ترصيت الخطوات عشان لما يرجع للـ IDLE يبدأ من الأول
        lastSimTime = millis();
        return; 
    }

    unsigned long now = millis();
    
    // الخطوة 0: توليد QR Code عشوائي وعرضه على الشاشة
    if (simStep == 0 && now - lastSimTime >= 2000) {
        String randomQR = "QR:BIN-USER-" + String(random(1000, 9999));
        app.receiveBackendCommand(randomQR); // بعتنا الكود للـ S3
        Serial.println(">>> Simulated Backend: Sent new QR Code <<<");
        Serial.println(randomQR);
        simStep = 1;
        lastSimTime = now;
    }
    // الخطوة 1: بعد عرض الـ QR بـ 7 ثواني، نبعت أمر التشغيل
    else if (simStep == 1 && now - lastSimTime >= 7000) {
        app.receiveBackendCommand("START_BIN"); // بعتنا أمر البداية للـ S3
        Serial.println(">>> Simulated Backend: Sent START_BIN Command <<<");
        
        // السيستم دلوقتي هيدخل في جلسة، والمحاكاة هتقف لحد ما الجلسة تخلص
    }
}

void setup() {
    Serial.begin(115200);
    display.init();
    app.init();
    Serial.println(">>> ESP32-S3 System Ready <<<");
}

void loop() {
    // تشغيل اللوجيك الأساسي للسيستم
    app.run();
    
    // تشغيل المحاكاة المؤقتة
    simulateBackend(); 
}