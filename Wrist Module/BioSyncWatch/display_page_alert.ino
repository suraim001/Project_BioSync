void drawAlertPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println("ALERTS");

    display.println("-----------");

    if(motion.fallDetected)
    {
        display.println("FALL DETECTED");
    }
    else if(ring.spo2 > 0 &&
            ring.spo2 < 92)
    {
        display.println("LOW SpO2");
    }
    else if(ring.heartRate > 130)
    {
        display.println("HIGH HR");
    }
    else
    {
        display.println("NO ALERTS");
    }

    display.display();
}