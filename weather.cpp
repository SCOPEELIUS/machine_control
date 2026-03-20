#include "weather.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

Weather::Weather(QObject *parent)
    : QObject(parent), m_manager(new QNetworkAccessManager(this))
{
    // Load the backend first
    QNetworkInformation::loadDefaultBackend();
    m_suggestions= new QStringListModel(this);
    m_updateTimer = new QTimer(this);

    // Get the instance
    m_netInfo = QNetworkInformation::instance();

    // THIS IS THE CRITICAL CHECK!
    if (m_netInfo) {
        // Only call reachability() if m_netInfo is NOT null
        m_netWorkPresent = m_netInfo->reachability() == QNetworkInformation::Reachability::Online;

        if(m_netWorkPresent){
            qInfo() << "Network present";
        } else {
            qInfo() << "Network not Present";
        }

        connect(m_netInfo, &QNetworkInformation::reachabilityChanged, this, &Weather::onNetworkStateChanged);
    } else {
        // If m_netInfo failed to load, assume offline and print a warning
        qWarning() << "CRITICAL: QNetworkInformation::instance() is null! Network tracking disabled.";
        m_netWorkPresent = false;
    }

    m_cityName = "Arusha, Tanzania";
    emit weatherUpdated();

    // 3. If we are online, fetch Arusha's coordinates immediately!
    if (m_netWorkPresent) {
        // Coordinates for Arusha
        fetchWeatherByCoords(-3.3667, 36.6833);
    }
    connect(m_updateTimer, &QTimer::timeout, this, &Weather::updateCurrentWeather);
    m_updateTimer->start(20 * 1000);
}


void Weather::fetchSuggestions(const QString &query)
{
    if(!m_netWorkPresent || query.length()<2){
        emit suggestionsChanged();
        return;
    }
    m_updateTimer->start();
    QString urlStr = QString("https://geocoding-api.open-meteo.com/v1/search?name=%1&count=5&format=json").arg(query);
    QNetworkReply *reply=m_manager->get(QNetworkRequest(QUrl(urlStr)));
    connect(reply,&QNetworkReply::finished,this,[this,reply](){
        if(reply->error() == QNetworkReply::NoError){
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            QJsonArray results = doc.object().value("results").toArray();

            QStringList newSuggestions;
            for (int i=0; i<results.size(); i++){
                QJsonObject cityData  = results[i].toObject();
                QString fullName = cityData["name"].toString() + ", " + cityData["country"].toString();
                newSuggestions.append(fullName);
            }
            m_suggestions->setStringList(newSuggestions);

            emit suggestionsChanged();
        }
        reply->deleteLater();
    });
}

void Weather::searchSelectedCity(int index)
{
    QStringList currentList = m_suggestions->stringList();
    if (index >= 0 && index < currentList.length()) {
        QString clickedCity = currentList[index];
        qDebug() << "User clicked on:" << clickedCity;

        // 3. Run the exact same search logic as before!
        searchCity(clickedCity);
    }
}

bool Weather::isOnline() const
{
    return m_netWorkPresent;
}

void Weather::searchCity(const QString &cityName)
{
    if (!m_netWorkPresent) return;
    m_updateTimer->start();
    QString urlStr = QString("https://geocoding-api.open-meteo.com/v1/search?name=%1&count=1&format=json").arg(cityName);
    QNetworkReply *reply = m_manager->get(QNetworkRequest(QUrl(urlStr)));

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            QJsonArray results = doc.object().value("results").toArray();

            if (!results.isEmpty()) {
                QJsonObject cityData = results[0].toObject();
                double lat = cityData["latitude"].toDouble();
                double lon = cityData["longitude"].toDouble();
                m_currentLat = lat;
                m_currentLon = lon;

                m_cityName = cityData["name"].toString() + ", " + cityData["country"].toString();

                // Step 2: Fetch the actual weather
                fetchWeatherByCoords(lat, lon);
            }
        }
        reply->deleteLater();
    });

}

void Weather::fetchWeatherByCoords(double lat, double lon)
{
    if(!m_netWorkPresent) return;

    QString urlStr = QString("https://api.open-meteo.com/v1/forecast?latitude=%1&longitude=%2&current=temperature_2m,relative_humidity_2m,rain,wind_speed_10m").arg(lat).arg(lon);
    QNetworkReply *reply = m_manager->get(QNetworkRequest(QUrl(urlStr)));
    connect(reply, &QNetworkReply::finished,this,[this,reply](){
        if (reply->error() == QNetworkReply::NoError) {
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            QJsonObject currentObj = doc.object().value("current").toObject();

            // Extract the numbers
            double temp = currentObj["temperature_2m"].toDouble();
            int humidity = currentObj["relative_humidity_2m"].toInt();
            double rain = currentObj["rain"].toDouble();
            double wind = currentObj["wind_speed_10m"].toDouble();

            // Format them cleanly for QML display
            m_temperature = QString::number(temp, 'f', 1) + "°C";
            m_humidity = QString::number(humidity) + "%";
            m_rain = QString::number(rain, 'f', 1) + " mm";
            m_windSpeed = QString::number(wind, 'f', 1) + " km/h";

            qDebug()<< m_temperature+" - "+ m_humidity + " - "+ m_rain +" - "+m_windSpeed;
            m_updateTimer->start();

            // Tell QML the data is ready!
            emit weatherUpdated();
        }
        reply->deleteLater();
    });
}

void Weather::onNetworkStateChanged(QNetworkInformation::Reachability reachability)
{
    switch (reachability) {
    case QNetworkInformation::Reachability::Unknown:
        qDebug() << "Network reachability is unknown.";
        m_netWorkPresent=false;
        break;
    case QNetworkInformation::Reachability::Disconnected:
        qDebug() << "Network is disconnected.";
        m_netWorkPresent=false;
        break;
    case QNetworkInformation::Reachability::Online:
        qDebug() << "Network is online.";
        m_netWorkPresent=true;
        break;
    }

    emit networkStateChanged();
}

void Weather::updateCurrentWeather()
{
    if (m_netWorkPresent) {
        qDebug() << "Timer tick: Auto-updating weather for current location...";
        fetchWeatherByCoords(m_currentLat, m_currentLon);
    }
}

