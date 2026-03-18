// Содержимое страниц прямо в коде (временное решение)
const pageContents = {
    0: `<div class="grid grid-cols-2 gap-6">
            <!-- Температуры -->
            <div class="bg-zinc-900 rounded-2xl p-6">
                <h2 class="text-green-400 text-lg mb-4">ТЕМПЕРАТУРЫ</h2>
                <div class="grid grid-cols-3 gap-6">
                    <div class="text-center">
                        <div class="w-28 h-28 mx-auto rounded-full border-8 border-green-400 flex items-center justify-center text-3xl mono">92°</div>
                        <div class="mt-3 text-sm">Масло</div>
                    </div>
                    <div class="text-center">
                        <div class="w-28 h-28 mx-auto rounded-full border-8 border-yellow-400 flex items-center justify-center text-3xl mono">68°</div>
                        <div class="mt-3 text-sm">Гидравлика</div>
                    </div>
                    <div class="text-center">
                        <div class="w-28 h-28 mx-auto rounded-full border-8 border-green-400 flex items-center justify-center text-3xl mono">+18°</div>
                        <div class="mt-3 text-sm">Окружающая</div>
                    </div>
                </div>
            </div>

            <!-- Уровни -->
            <div class="bg-zinc-900 rounded-2xl p-6">
                <h2 class="text-green-400 text-lg mb-4">УРОВНИ</h2>
                <div class="space-y-6">
                    <div>
                        <div class="flex justify-between text-sm mb-1">
                            <span>Топливо (левый бак)</span>
                            <span class="mono">68 %</span>
                        </div>
                        <div class="h-6 bg-gray-700 rounded-full overflow-hidden">
                            <div class="h-full bg-green-400 w-[68%]"></div>
                        </div>
                    </div>
                    <div>
                        <div class="flex justify-between text-sm mb-1">
                            <span>Охлаждающая жидкость</span>
                            <span class="mono">91 %</span>
                        </div>
                        <div class="h-6 bg-gray-700 rounded-full overflow-hidden">
                            <div class="h-full bg-green-400 w-[91%]"></div>
                        </div>
                    </div>
                </div>
            </div>

            <!-- Давления -->
            <div class="bg-zinc-900 rounded-2xl p-6 col-span-2 grid grid-cols-3 gap-6">
                <div>
                    <div class="text-sm mb-2">Давление рулевое</div>
                    <div class="mono text-5xl text-green-400">142</div>
                    <div class="text-xs">бар</div>
                    <div class="h-3 bg-green-500 rounded mt-3 w-4/5"></div>
                </div>
                <div>
                    <div class="text-sm mb-2">Пневмосистема</div>
                    <div class="mono text-5xl text-green-400">8.4</div>
                    <div class="text-xs">бар</div>
                    <div class="h-3 bg-green-500 rounded mt-3 w-3/4"></div>
                </div>
                <div>
                    <div class="text-sm mb-2">Гидроцилиндры стрелы</div>
                    <div class="flex gap-4">
                        <div class="text-center">
                            <div class="mono text-4xl text-green-400">218</div>
                            <div class="text-[10px]">Левый</div>
                        </div>
                        <div class="text-center">
                            <div class="mono text-4xl text-green-400">215</div>
                            <div class="text-[10px]">Правый</div>
                        </div>
                    </div>
                </div>
            </div>

            <!-- ЗНУ + Педали -->
            <div class="bg-zinc-900 rounded-2xl p-6 col-span-2">
                <div class="grid grid-cols-2 gap-8">
                    <div>
                        <h3 class="text-green-400">ЗНУ</h3>
                        <div class="flex items-end gap-8 mt-6">
                            <div class="flex-1">
                                <div class="text-6xl mono text-yellow-400">74%</div>
                                <div class="text-sm">Положение</div>
                            </div>
                            <div class="flex-1">
                                <div class="text-6xl mono text-green-400">2.8 кН</div>
                                <div class="text-sm">Усилие</div>
                            </div>
                        </div>
                    </div>
                    <div>
                        <h3 class="text-green-400">Педали</h3>
                        <div class="mt-4 space-y-3">
                            <div class="flex justify-between items-center">
                                <span>Акселератор Л</span>
                                <div class="h-4 bg-green-400 w-3/4 rounded"></div>
                                <span class="mono w-12 text-right">68%</span>
                            </div>
                            <div class="flex justify-between items-center">
                                <span>Акселератор П</span>
                                <div class="h-4 bg-green-400 w-1/2 rounded"></div>
                                <span class="mono w-12 text-right">42%</span>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>`,
    
    1: `<div class="bg-zinc-900 rounded-3xl p-8">
            <table class="w-full text-left mono">
                <thead class="border-b border-green-500">
                    <tr class="text-green-400">
                        <th class="py-4">Параметр</th>
                        <th class="py-4">Значение</th>
                        <th class="py-4">Статус</th>
                    </tr>
                </thead>
                <tbody class="divide-y divide-zinc-800 text-lg">
                    <tr><td class="py-4">Температура масла</td><td>92 °C</td><td class="text-green-400">Норма</td></tr>
                    <tr><td class="py-4">Температура гидравлики</td><td>68 °C</td><td class="text-yellow-400">Предупреждение</td></tr>
                    <tr><td class="py-4">Усилие на ЗНУ</td><td>74 %</td><td class="text-green-400">Норма</td></tr>
                    <tr><td class="py-4">Давление рулевое</td><td>142 бар</td><td class="text-green-400">Норма</td></tr>
                    <tr><td class="py-4">Уровень топлива</td><td>68 %</td><td class="text-green-400">Норма</td></tr>
                </tbody>
            </table>
        </div>`,
    
    2: `<div class="grid grid-cols-4 gap-4">
            <button onclick="toggleLight(this)" class="bg-zinc-900 hover:bg-green-900 p-6 rounded-2xl text-center text-2xl">Поворот Л</button>
            <button onclick="toggleLight(this)" class="bg-zinc-900 hover:bg-green-900 p-6 rounded-2xl text-center text-2xl">Поворот П</button>
            <button onclick="toggleLight(this)" class="bg-red-900 p-6 rounded-2xl text-center text-2xl font-bold">АВАРИЙКА</button>
            <button onclick="toggleLight(this)" class="bg-zinc-900 hover:bg-green-900 p-6 rounded-2xl text-center text-2xl">Дальний</button>
        </div>
        <div class="mt-8 bg-zinc-900 rounded-3xl p-8">
            <h3 class="text-green-400 mb-4">Диагностика ламп</h3>
            <div class="grid grid-cols-3 gap-4 text-sm">
                <div class="bg-green-900 p-4 rounded-xl">Поворот Л — Норма (1.9 А)</div>
                <div class="bg-red-900 p-4 rounded-xl">Стоп П — Обрыв</div>
                <div class="bg-green-900 p-4 rounded-xl">Рабочая фара 3 — Норма</div>
            </div>
        </div>`,
    
    3: `<div class="grid grid-cols-2 gap-8">
            <div class="space-y-6">
                <button onclick="this.classList.toggle('bg-green-600')" 
                        class="w-full bg-zinc-900 hover:bg-green-700 p-8 text-3xl rounded-3xl">Дивертор ЗРО (быстросъём)</button>
                <button onclick="this.classList.toggle('bg-green-600')" 
                        class="w-full bg-zinc-900 hover:bg-green-700 p-8 text-3xl rounded-3xl">Передний ВОМ</button>
            </div>
            <div class="bg-zinc-900 rounded-3xl p-8">
                <div class="text-green-400 text-xl mb-4">Режимы</div>
                <label class="flex items-center gap-4 mb-6">
                    <input type="checkbox" class="w-8 h-8 accent-green-400"> Плавающий режим
                </label>
                <label class="flex items-center gap-4">
                    <input type="checkbox" class="w-8 h-8 accent-green-400"> Автопозиционирование
                </label>
            </div>
        </div>`,
    
    4: `<div class="bg-red-900/30 border border-red-600 p-8 rounded-3xl text-center text-4xl font-bold mb-6">
            МУФТА ВЕНТИЛЯТОРА — ВКЛ (по температуре)
        </div>
        <button onclick="alert('Аварийное отключение активировано!')" 
                class="w-full py-12 bg-red-700 text-white text-4xl font-bold rounded-3xl hover:bg-red-600">
            АВАРИЙНОЕ ОТКЛЮЧЕНИЕ
        </button>`,
    
    5: `<div class="bg-zinc-900 rounded-3xl p-8">
            <div class="flex justify-between items-center mb-6">
                <div class="text-3xl text-red-400">Активных ошибок: 2</div>
                <button onclick="resetErrors()" class="px-10 py-4 bg-red-700 rounded-2xl text-xl">Сбросить все</button>
            </div>
            <div class="space-y-4 text-lg">
                <div class="flex gap-6 bg-red-900/50 p-6 rounded-2xl">
                    <div>P-1234</div>
                    <div class="flex-1">Обрыв тензодатчика ЗНУ</div>
                    <div class="text-green-400">14:32</div>
                </div>
            </div>
        </div>`,
    
    6: `<div class="bg-zinc-900 p-8 rounded-3xl text-center text-2xl">
            Полная таблица всех параметров<br>
            <span class="text-green-400 text-sm mt-8 block">(в реальном приложении — экспорт в CSV)</span>
        </div>`
};

// Функция загрузки страницы (теперь из объекта)
function loadPage(pageNumber) {
    document.getElementById(`page-${pageNumber}`).innerHTML = pageContents[pageNumber] || 'Страница не найдена';
}

// Функции переключения вкладок
function switchTab(n) {
    document.querySelectorAll('.tab-page').forEach(p => p.classList.add('hidden'));
    document.getElementById('page-' + n).classList.remove('hidden');
    
    if (document.getElementById(`page-${n}`).children.length === 0) {
        loadPage(n);
    }
    
    document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('tab-active'));
    document.getElementById('tab-' + n).classList.add('tab-active');
}

// Функция для переключения освещения
function toggleLight(btn) {
    btn.classList.toggle('bg-green-600');
    btn.classList.toggle('text-black');
}

// Функция сброса ошибок
function resetErrors() {
    if (confirm('Сбросить все ошибки?')) {
        document.getElementById('errors-count').innerHTML = 'Ошибок: 0';
        alert('Ошибки сброшены!');
    }
}

// Авто-обновление времени и RPM
setInterval(() => {
    const now = new Date();
    document.getElementById('time').textContent = now.getHours().toString().padStart(2,'0') + ':' + 
                                                 now.getMinutes().toString().padStart(2,'0');
    
    const rpm = Math.floor(1200 + Math.random() * 800);
    document.getElementById('rpm').innerHTML = rpm + ' <span class="text-sm">об/мин</span>';
}, 3000);

// Запуск на Главную при загрузке
document.addEventListener('DOMContentLoaded', function() {
    switchTab(0);
});
