void drawGPSPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println("GPS");

    display.println("-----------");

    if(gps.valid)
    {
        display.print("SAT:");
        display.println(gps.satellites);

        display.print("SPD:");
        display.print(gps.speed,1);
        display.println("kmh");

        display.print("HDOP:");
        display.println(gps.hdop,1);
    }
    else
    {
        display.println("NO GPS FIX ...");
    }

    display.display();
}