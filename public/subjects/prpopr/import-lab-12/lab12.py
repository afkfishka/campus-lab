import os
import webbrowser
import folium

class GeoTourismObject:
    def __init__(self, name, obj_type, elevation, lat, lon):
        self.name = name
        self.obj_type = obj_type
        self.elevation = elevation
        self.lat = lat
        self.lon = lon
        self.__base_accessibility = 1.0 if obj_type == 'Вершина' else 1.5

    def __repr__(self):
        return f'[{self.obj_type}] "{self.name}" ({self.elevation} м)'

    def calculate_slope_index(self):
        return round(self.elevation * self.__base_accessibility / 100, 2)

print('[1/4] Запуск ГИС-препроцессора. Валидация входных данных рельефа ХМАО...')
raw_field_data = [
    {'name': 'г. Народная (Приполярный Урал)', 'type': 'Вершина', 'elevation': 1895, 'lat': 65.0347, 'lon': 60.1133},
    {'name': 'г. Неройка (Приполярный Урал)', 'type': 'Вершина', 'elevation': 1645, 'lat': 64.5667, 'lon': 59.5492},
    {'name': 'ГЛК "Хвойный урман" (Ханты-Мансийск)', 'type': 'ГЛК', 'elevation': 110, 'lat': 60.9922, 'lon': 69.0011},
    {'name': 'ГЛК "Каменный мыс" (Сургут)', 'type': 'ГЛК', 'elevation': 70, 'lat': 61.1689, 'lon': 73.4772},
    {'name': 'База отдыха "Сказка" (Нефтеюганск)', 'type': 'База отдыха', 'elevation': 45, 'lat': 61.1214, 'lon': 72.5812},
    {'name': 'Этно-стойбище (Нягань)', 'type': 'Этно-туризм', 'elevation': 50, 'lat': 62.1455, 'lon': 65.4122},
    {'name': 'Гора Люлин-Вор (Северный Сосьвинский край)', 'type': 'Вершина', 'elevation': 310, 'lat': 61.9841, 'lon': 61.2215},
    {'name': 'Гипотетическая туристическая база', 'type': 'База отдыха', 'elevation': 80, 'lat': 'шестьдесят один градус', 'lon': 69.1},
    {'name': 'Гипотетический горнолыжный комплекс', 'type': 'ГЛК', 'elevation': None, 'lat': 61.2, 'lon': 73.4}
]

validated_database = []
for index, raw_obj in enumerate(raw_field_data, 1):
    try:
        if raw_obj['lat'] is None or raw_obj['lon'] is None:
            raise ValueError('Пропущены географические координаты GPS.')
        if (not isinstance(raw_obj['lat'], (int, float))
                or not isinstance(raw_obj['lon'], (int, float))):
            raise TypeError('Географические координаты должны быть числами.')
        if (not -90 <= raw_obj['lat'] <= 90
                or not -180 <= raw_obj['lon'] <= 180):
            raise ValueError('Координаты вне допустимого диапазона.')
        if not isinstance(raw_obj['elevation'], (int, float)):
            kind = type(raw_obj['elevation']).__name__
            raise TypeError(f'Высота должна быть числом, получен тип: {kind}.')
        clean_object = GeoTourismObject(
            raw_obj['name'], raw_obj['type'], raw_obj['elevation'],
            raw_obj['lat'], raw_obj['lon']
        )
        validated_database.append(clean_object)
    except TypeError as type_err:
        print(f'Запись №{index} "{raw_obj["name"]}" ОТКЛОНЕНА. '
              f'Ошибка типа: {type_err}')
    except ValueError as val_err:
        print(f'Запись №{index} "{raw_obj["name"]}" ОТКЛОНЕНА. '
              f'Логическая ошибка: {val_err}')

print(f'\n[2/4] Очистка завершена. Допущено объектов: {len(validated_database)} из {len(raw_field_data)}.')
sorted_all = sorted(validated_database, key=lambda x: x.calculate_slope_index(), reverse=True)
expressed_relief = [obj for obj in validated_database if obj.elevation > 50]
sorted_by_slope = sorted(expressed_relief, key=lambda x: x.calculate_slope_index(), reverse=True)

print('-' * 85)
print(f'{"№":<3} | {"Наименование объекта":<45} | {"Высота":<8} | Индекс уклона')
for pos, item in enumerate(sorted_all, 1):
    print(f'{pos:<3} | {item.name:<45} | {item.elevation:<6} м | {item.calculate_slope_index():<12}')
print('-' * 85)
print(f'Объектов с высотой более 50 м: {len(sorted_by_slope)}')

print('\n[3/4] Математическое моделирование потенциала и генерация ГИС-слоев...')
mountain_center = {'lat': 64.8000, 'lon': 59.8333}
map_khmao = folium.Map(location=[62.0, 69.0], zoom_start=5,
                        tiles='https://server.arcgisonline.com/ArcGIS/rest/services/World_Topo_Map/MapServer/tile/{z}/{y}/{x}',
                        attr='Tiles © Esri')

for obj in sorted_by_slope:
    distance = ((obj.lat - mountain_center['lat'])**2
                + (obj.lon - mountain_center['lon'])**2)**0.5
    height_score = min(obj.elevation / 1500 * 60, 60)
    distance_score = max(40 - distance * 5, 0)
    potential_score = round(height_score + distance_score, 1)
    if potential_score > 70:
        marker_color = 'purple'
    elif potential_score > 30:
        marker_color = 'blue'
    else:
        marker_color = 'green'
    html_popup = f'<b>{obj.name}</b><br>Потенциал: {potential_score} / 100'
    folium.Marker(
        location=[obj.lat, obj.lon],
        popup=folium.Popup(html_popup, max_width=260),
        icon=folium.Icon(color=marker_color),
        tooltip=obj.name
    ).add_to(map_khmao)

print('\n[4/4] Экспорт геоинформационной модели в веб-формат...')
output_file = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'khmao_relief_potential.html')
map_khmao.save(output_file)
print('Интерактивная карта сохранена: khmao_relief_potential.html')
if os.path.exists(output_file):
    webbrowser.open('file:///' + output_file.replace(os.sep, '/'))
