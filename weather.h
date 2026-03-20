#ifndef WEATHER_H
#define WEATHER_H

#include <QObject>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QAuthenticator>
#include <QNetworkProxy>
#include <QNetworkInformation>
#include <QTimer>
#include <QStringListModel>


class Weather : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool isOnline READ isOnline NOTIFY networkStateChanged)
    Q_PROPERTY(QVariant suggestions READ suggestions NOTIFY suggestionsChanged)
    Q_PROPERTY(QString cityName READ cityName NOTIFY weatherUpdated)
    Q_PROPERTY(QString temperature READ temperature NOTIFY weatherUpdated)
    Q_PROPERTY(QString humidity READ humidity NOTIFY weatherUpdated)
    Q_PROPERTY(QString rain READ rain NOTIFY weatherUpdated)
    Q_PROPERTY(QString windSpeed READ windSpeed NOTIFY weatherUpdated)


public:
    explicit Weather(QObject *parent = nullptr);

    // Callables from QML
    Q_INVOKABLE void searchCity(const QString &cityName);
    Q_INVOKABLE void fetchSuggestions(const QString &query);
    Q_INVOKABLE void searchSelectedCity(int index);

    // Getters
    QString cityName() const { return m_cityName; }
    QString temperature() const { return m_temperature; }
    QString humidity() const { return m_humidity; }
    QString rain() const { return m_rain; }
    QString windSpeed() const { return m_windSpeed; }
    QVariant suggestions() const {return QVariant::fromValue(m_suggestions);}
    bool isOnline() const;

private:
    void fetchWeatherByCoords(double lat, double lon);

signals:
    void weatherUpdated();
    void suggestionsChanged();
    void networkStateChanged();


private slots:

    void onNetworkStateChanged(QNetworkInformation::Reachability reachability);
    void updateCurrentWeather();

private:

    QNetworkInformation* m_netInfo=nullptr;
    QNetworkAccessManager *m_manager;

    // --- Physical Storage Variables ---
    double m_currentLat = -3.3667; // Default to Arusha
    double m_currentLon = 36.6833;
    QString m_cityName = "--";
    QString m_temperature = "--";
    QString m_humidity = "--";
    QString m_rain = "--";
    QString m_windSpeed = "--";
    QStringListModel* m_suggestions;
    bool m_netWorkPresent;
    QTimer *m_updateTimer;

};

#endif // WEATHER_H
