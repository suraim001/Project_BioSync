void drawBatteryPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println("BATTERY");

    display.println("-----------");

    display.print("WATCH:");

    display.print(
        status.watchPercent);

    display.println("%");

    display.print("V:");

    display.println(
        status.watchVoltage,
        2);

    display.println();

    display.print("RING:");

    display.print(
        ring.batteryPercent);

    display.println("%");

    display.print("V:");

    display.println(
        ring.batteryVoltage,
        2);

    display.display();
}