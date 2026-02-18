# LinTechWeather API

___________________________________________

### Description
This is an API that can find the current weather information in any location. 
By combining both geolocation-API's and weather services API's, this is the only 
API you'll need too beautifully display weather data on any website.

We'll start by giving you instructions about how to use the API.

___________________________________________

## Instructions to use the API
There are a lot of cities with the same name in the world (for example, 
there are 34 Springfield's in the US). For this reason, we've separated
the geo data and weather data to allow you to decide how you want to deal
with this issue. Obviously, you can automate this yourself.

Start using the API:
To find your location of choice, replace ***location*** with the real name.

http://kontoret.onvo.se:10380/api/v1/geo?city=location

You will then receive a JSON response, containing all information you
should need proceed. 

In this example, we've replaced ***location*** with ***Stockholm***

    {
        "results": [
            {
            "id": 2673730,
            "name": "Stockholm",
            "latitude": 59.32938,
            "longitude": 18.06871,
            "elevation": 17,
            "feature_code": "PPLC",
            "country_code": "SE",
            "admin1_id": 2673722,
            "admin2_id": 2673723,
            "timezone": "Europe/Stockholm",
            "population": 1515017,
            "country_id": 2661886,
            "country": "Sweden",
            "admin1": "Stockholm",
            "admin2": "Stockholm Municipality"
    },

If this is the wrong Stockholm, don't worry, this is only the first result. You'll receive information
about every location with the name Stockholm in the world. We left that out to keep this README from
being 300 lines long.

Now, extract the coordinates from this JSON data. We'll stick with using Stockholm
as our example. As you can see on line 3 and 4, we get Stockholm's latitude and longitude,
which is the two parameters we need for our next link - the one that contains the weather data.

    "latitude": 59.32938,
    "longitude": 18.06871,

    http://kontoret.onvo.se:10380/api/v1/weather?lat=latitude&lon=longitude

To find Stockholm's weather data, replace ***latitude*** and ***longitude***
with the actual coordinates. 

http://kontoret.onvo.se:10380/api/v1/weather?lat=59.32938&lon=18.06871

Ta-da! You will now see Stockholm's weather, live, in formatted JSON:

    {
        "latitude": 59.3289,
        "longitude": 18.072357,
        "generationtime_ms": 0.0514984130859375,
        "utc_offset_seconds": 0,
        "timezone": "GMT",
        "timezone_abbreviation": "GMT",
        "elevation": 24,
        "current_weather_units": {
            "time": "iso8601",
            "interval": "seconds",
            "temperature": "°C",
            "windspeed": "km/h",
            "winddirection": "°",
            "is_day": "",
            "weathercode": "wmo code"
        },
        "current_weather": {
            "time": "2025-12-08T12:45",
            "interval": 900,
            "temperature": 7.5,
            "windspeed": 24.1,
            "winddirection": 156,
            "is_day": 1,
            "weathercode": 53
        }
    }

> "But what the hell does "weathercode": 53 mean?"

### The weather code given has the following meaning:
    0 Clear sky
    1, 2, 3 Mainly clear, partly cloudy, and overcast
    45, 48 Fog and depositing rime fog
    51, 53, 55 Drizzle: Light, moderate, and dense intensity
    56, 57 Freezing Drizzle: Light and dense intensity
    61, 63, 65 Rain: Slight, moderate and heavy intensity
    66, 67 Freezing Rain: Light and heavy intensity
    71, 73, 75 Snow fall: Slight, moderate, and heavy intensity
    77 Snow grains
    80, 81, 82 Rain showers: Slight, moderate, and violent
    85, 86 Snow showers slight and heavy
    95 * Thunderstorm: Slight or moderate
    96, 99 * Thunderstorm with slight and heavy hail

Everything else should be self-explanatory.

___________________________________________

Do you want to run the server yourself?

# Running Server Instructions

## Quick Start

### Production Server (Port 10380)
```bash
# Start server in current terminal (blocking)
make run

# Or start server in detached tmux session (background)
make run-tmux
```

### Local Development Server (Port 8080)
```bash
# Start local development server (current terminal)
make run-local
```

## Server Management

### Check if tmux server is running
```bash
tmux list-sessions
```

### Attach to see server output
```bash
tmux attach -t weather-server
```

### Detach from tmux session (server keeps running)
Press: **Ctrl+B**, then **D**

### Stop the tmux server
```bash
make kill-server
```

## Port Information

| Command | Port | Purpose |
|---------|------|---------|
| `make run` / `make run-tmux` | **10380** | Production deployment |
| `make run-local` | **8080** | Local development |

## Tips

- Use **`make run-local`** for development - easier to access on port 8080
- Use **`make run-tmux`** for production - server runs in background
- Use **`make run`** for debugging - see output directly in terminal

## Test the API via the terminal with this command and curl installed:

curl -l '127.0.0.1:8080/api/v1/geo?city=Stockholm'

curl -l '127.0.0.1:8080/api/v1/weather?lat=59.3293&lon=18.0686'

curl -l '127.0.0.1:8080/api/v1/invalidpath'

___________________________________________