void drawConnectionPage()
{
    display.clearDisplay();
    
    drawStatusIcons();

    display.setCursor(0,0);

    display.println("CONNECTION");

    display.println("-----------");

    display.print("RING: ");

    display.println(
        status.bleConnected ?
        "OK" :
        "FAIL");

    display.print("PHONE: ");

    display.println(
        status.phoneConnected ?
        "OK" :
        "FAIL");

    display.print("GPS: ");

    display.println(
        status.gpsConnected ?
        "OK" :
        "FAIL");

    display.print("IMU: ");

    display.println(
        status.imuConnected ?
        "OK" :
        "FAIL");

    display.display();
}

void drawStatusIcons()
{
    if(status.phoneConnected)
    {
        display.setCursor(110,0);
        display.print("P");
    }

    if(status.bleConnected)
    {
        display.setCursor(120,0);
        display.print("R");
    }
}