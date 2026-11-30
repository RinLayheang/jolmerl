"""Synthetic books for testing the JolMerl screens."""
from pathlib import Path

HERE = Path(__file__).resolve().parent

BOOKS = [
    ("The Last Lighthouse", "Mara Reyes", "Adventure", "A storm isolates a young keeper on a remote island."),
    ("Letters from a Small Town", "Eli Navarro", "Literary", "A stack of old letters brings two neighbors together."),
    ("The Quiet Wild", "June Park", "Nature", "Field notes from a year spent listening to the forest."),
    ("A Map of Small Things", "Nora Bell", "Travel", "An illustrated guide to the overlooked details of a city."),
    ("Midnight at Platform Nine", "Amir Cole", "Mystery", "A train arrives with an empty carriage and a single clue."),
    ("The Paper Garden", "Sofia Chen", "Literary", "An artist rebuilds her childhood garden one paper flower at a time."),
    ("Beyond the Blue Ridge", "Tomas Vale", "Adventure", "Two hikers follow an unmarked trail through the mountains."),
    ("The Bookshop on Willow Lane", "Nina Imani", "Literary", "A forgotten book changes the plans of a reluctant bookseller."),
    ("The Geometry of Rain", "Milo Tran", "Science", "A field guide to everyday weather, from fog to flash floods."),
    ("Where the River Turns", "Lena Sok", "Travel", "An account of life along a river and the people who rely on it."),
    ("A House of Clocks", "Owen Reed", "Mystery", "Every clock in an inherited house stops at a different hour."),
    ("Field Notes on Light", "Ada Lim", "Science", "Simple observations that explain why the sky changes color."),
    ("The Orchard Keeper", "Ivy Dara", "Nature", "A gardener describes the rhythms of an orchard across four seasons."),
    ("The Northbound Ferry", "Sam Rowan", "Adventure", "A shy passenger sets out to return a suitcase before dawn."),
]

SCENES = [
    "By morning, the wind had cleared the street. A bell rang twice, and the sound carried farther than it should have. There was time to turn back, but the road ahead looked different in the light.",
    "The next entry in the notebook had no date. There was only an address, a sketch of the doorway, and a sentence underlined three times: ask what happened after the rain.",
    "At dusk, the answer was finally clear. The thing they had spent the day looking for had been waiting where the journey began. They walked back slowly, knowing there would be more to see tomorrow.",
]


def seed_books():
    books = {}
    for index, (title, author, category, description) in enumerate(BOOKS, start=1):
        key = str(index)
        pdf = index == 4
        books[key] = dict(
            id=key, title=title, author=author, category=category, year=2026,
            description=description, file_type="PDF" if pdf else "TXT",
            cover_url=f"/static/img/demo/{key}.jpg",
            pages=[f"{description}\n\n{scene}" for scene in SCENES],
            pdf=(HERE / "demo-sample.pdf").read_bytes() if pdf else None,
        )
    return books
