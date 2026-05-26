int currentPage = 0;
const int TOTAL_PAGES = 8;
unsigned long pageTimer = 0;


void nextPage()
{
    currentPage++;

    if(currentPage >= TOTAL_PAGES)
    {
        currentPage = 0;
    }
}

void drawCurrentPage()
{
    switch(currentPage)
    {
        case 3:
            drawHealthPage();
            break;

        case 4:
            drawGPSPage();
            break;

        case 5:
            drawMotionPage();
            break;

        case 6:
            drawOrientationPage();
            break;

        case 7:
            drawAlertPage();
            break;

        case 2:
            drawConnectionPage();
            break;

        case 0:
            drawSystemPage();
            break;

        case 1: 
            drawBatteryPage();
            break;
    }
}

void initDisplay()
{
    Wire.begin(
        OLED_SDA,
        OLED_SCL);

    if(!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C))
    {
        Serial.println( 
            "OLED FAILED");

        while(true);
    }

    display.clearDisplay();

    display.setTextColor(
        SSD1306_WHITE);

    display.setTextSize(1);

    display.setCursor(0,0);

    display.println(
        "BioSync Watch");

    display.display();

    delay(1000);
}

void updateDisplay()
{
    static unsigned long lastUpdate = 0;

    if(millis() - lastUpdate < 200)
        return;

    lastUpdate = millis();

    if(millis() - pageTimer > 3000)
    {
        pageTimer = millis();

        nextPage();
    }

    drawCurrentPage();
}
